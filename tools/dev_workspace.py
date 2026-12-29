"""Worktree-local leases and content-addressed source protection. Standard library only."""
import contextlib
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
STATE = BUILD / "dev"


def git(*args):
    return subprocess.check_output(["git", "--no-optional-locks", *args], cwd=ROOT, text=True).strip()


def digest(data):
    return hashlib.sha256(data).hexdigest()


def atomic(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as tmp:
        tmp.write(data)
        tmp.flush()
        os.fsync(tmp.fileno())
    os.replace(tmp.name, path)


def write_json(path, obj):
    atomic(path, (json.dumps(obj, indent=2, sort_keys=True) + "\n").encode())


@contextlib.contextmanager
def lease():
    """Exclusive across cooperating commands while the supervising process is alive."""
    if BUILD.resolve() != ROOT / "build" or STATE.resolve() != ROOT / "build/dev":
        raise RuntimeError("Refusing a redirected or shared build directory")
    STATE.mkdir(parents=True, exist_ok=True)
    with (STATE / "workspace.lock").open("a+b") as stream:
        stream.seek(0)
        try:
            if os.name == "nt":
                import msvcrt
                msvcrt.locking(stream.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(stream, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError as exc:
            raise RuntimeError("Worktree busy. Run an independent task in a separate git worktree.") from exc
        yield


def sources():
    files = subprocess.check_output(["git", "ls-files", "-co", "--exclude-standard", "-z",
                                     "--", "src", "include", "tools", "docs", "cmake", "*.md",
                                     "CMakeLists.txt", "CMakePresets.json"], cwd=ROOT)
    for name in sorted(set(files.decode().split("\0")) - {""}):
        path = ROOT / name
        if (name.startswith((".claude/", "build/", "ROM/", ".git/")) or not path.is_file()
                or path.resolve() != path or path.suffix.lower() not in
                {".cpp", ".h", ".hpp", ".inc", ".py", ".md", ".lua", ".cmake", ".json", ".jsonl", ".txt"}):
            continue
        yield name, path


def protect():
    manifest = {}
    for name, path in sources():
        content = path.read_bytes()
        sha = digest(content)
        save = STATE / "objects" / sha
        if not save.exists():
            atomic(save, content)
        manifest[name] = {"sha256": sha, "size": len(content)}
    result = STATE / "manifests" / (digest(json.dumps(manifest, sort_keys=True).encode()) + ".json")
    write_json(result, manifest)
    return {"manifest": str(result), "files": len(manifest)}


def check_stage_sources():
    """Catch truncated or unregistered test groups before building a partial suite."""
    folder = ROOT / "tools/stage"
    groups = re.findall(r"^STAGE_GROUP\(([a-z_]+)\)$", (folder / "groups.inc").read_text(), re.M)
    files = {p.stem for p in folder.glob("*.cpp")}
    if len(set(groups)) != len(groups) or files != set(groups):
        raise ValueError("Duplicate or mismatched stage groups in tools/stage/groups.inc")
    assertions = 0
    for name in groups:
        file = folder / (name + ".cpp")
        text = file.read_text(encoding="utf-8")
        if (f"int stage_{name}()" not in text or "return EXIT_FAILURE" in text or
                not text.rstrip().endswith("return EXIT_SUCCESS;\n}")):
            raise ValueError(f"Check {file} for truncation or a silent assertion")
        assertions += text.count("return stage_failure(")
    if assertions < 1375:  # original unsplit suite
        raise ValueError(f"Stage suite lost assertions ({assertions} remaining). Inspect changes before building.")
    return assertions


def replace_source(name, replacement, expected):
    path = dict(sources()).get(name)
    if not path or path.resolve() != path:
        raise ValueError("Only existing worktree source paths are accepted")
    data = Path(replacement).read_bytes()
    original = path.read_bytes()
    if digest(original) != expected:
        raise RuntimeError("Source changed since read. Reconcile edits before retrying.")
    if not data.strip() or len(data) < len(original) // 2 or b"\x00" in data:
        raise ValueError("Possible truncation. Review and split large changes manually.")
    data.decode("utf-8")
    saved = protect()
    if path.read_bytes() != original:
        raise RuntimeError("Concurrent edit detected")
    atomic(path, data)
    return {**saved, "path": name, "sha256": digest(data)}
