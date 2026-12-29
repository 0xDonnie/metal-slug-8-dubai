"""Local line and symbol search. Never crawls build trees, binary captures or linked worktrees."""
import hashlib
import re
import sqlite3

from dev_workspace import ROOT, STATE, sources

DB = STATE / "knowledge.sqlite"
SYMBOL = re.compile(r"^(?:[\w:<>,*& \[\]]+\s+)?([\w:]+)\s*\(")
INCLUDE = re.compile(r'^\s*#include\s+"([^"]+)"')


def classify(path, line):
    if path.endswith(".md"):
        return "docs", ""
    if path.endswith(".jsonl"):
        return "metadata", ""
    if path.startswith("reports/"):
        return "failure", ""
    match = INCLUDE.match(line)
    if match:
        return "dependency", match[1]
    if path.startswith(("tools/stage/", "tools/test_")) or "tests.cpp" in path:
        return "test", ""
    match = SYMBOL.match(line)
    if match and not line.startswith(" ") and match[1] not in {"if", "return", "while", "for"}:
        return ("declaration" if path.endswith((".h", ".hpp")) else "definition"), match[1]
    return "source", ""


def candidates():
    yield from sources()
    # Whitelist only text stop reports, never general build products.
    for prefix in ("play_reports", "live_reports", "play_and_report", "reports", "Release", "Debug"):
        folder = ROOT / "build" / prefix
        if folder.is_dir():
            for p in folder.glob("**/native_stop_report.txt"):
                if p.resolve() == p and p.stat().st_size < 100000:
                    yield "reports/" + prefix + "/" + p.relative_to(folder).as_posix(), p
    for p in (STATE / "failures").glob("*.json"):
        yield "reports/" + p.name, p


def update(db):
    db.execute("CREATE TABLE IF NOT EXISTS files(path TEXT PRIMARY KEY, sha TEXT)")
    db.execute("CREATE VIRTUAL TABLE IF NOT EXISTS lines USING fts5(path UNINDEXED, n UNINDEXED, kind, symbol, body, tokenize=\"unicode61 tokenchars '_'\")")
    previous = dict(db.execute("SELECT path,sha FROM files"))
    count = changed = 0
    for path, file in candidates():
        count += 1
        data = file.read_bytes()
        sha = hashlib.sha256(data).hexdigest()
        old = previous.pop(path, None)
        if sha == old:
            continue
        changed += 1
        if old:
            db.execute("DELETE FROM lines WHERE path=?", (path,))
        db.execute("INSERT OR REPLACE INTO files VALUES (?,?)", (path, sha))
        rows = ((path, i, *classify(path, line), line.strip()) for i, line in
                enumerate(data.decode("utf-8", "replace").splitlines(), 1) if line.strip())
        db.executemany("INSERT INTO lines VALUES (?,?,?,?,?)", rows)
    for path in previous:
        db.execute("DELETE FROM files WHERE path=?", (path,))
        db.execute("DELETE FROM lines WHERE path=?", (path,))
    return {"files": count, "updated": changed, "removed": len(previous), "database": str(DB)}


def query(args):
    with sqlite3.connect(DB) as db:
        stats = update(db)
        if args.action == "index":
            return stats
        term = args.query.strip()
        if not term:
            raise ValueError("A nonempty search term is required")
        if re.fullmatch(r"(?:0x|\$)?[0-9a-fA-F]{5,8}", term):
            address = int(term.lstrip("$"), 16)
            from recomp_registry import RECORDS, NATIVE_HANDLERS
            stats["handler"] = NATIVE_HANDLERS.get(address)
            stats["ranges"] = [r for r in RECORDS.values()
                               if int(r["offset"], 16) <= address < int(r["offset"], 16) + r["bytes"]]
            variants = [f"{address:06x}", f"0x{address:x}", f"0x{address:06x}", f"0x{address:08x}"]
            match = " OR ".join('"' + v + '"*' for v in variants)
        else:
            match = '"' + term.replace('"', '""') + '"'
        sql = "SELECT path,n,kind,symbol,body FROM lines WHERE lines MATCH ?"
        values = [match]
        if args.kind:
            sql += " AND kind=?"
            values.append(args.kind)
        sql += " ORDER BY symbol = ? COLLATE NOCASE DESC, rank, path, n LIMIT ?"
        stats["matches"] = [dict(path=p, line=n, kind=k, symbol=s, text=t[:400])
                            for p,n,k,s,t in db.execute(sql, values + [term, args.limit])]
        return stats
