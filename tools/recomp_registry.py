"""Validated ROM spans, evidence and census labels. Public projections preserve older tools."""
import json
from pathlib import Path
import re

PATH = Path(__file__).with_name("recomp_registry.jsonl")
LIMITS = {"P1": 0x100000, "P2": 0x200000, "M1": 0x20000}   # program ROMs of the 68000 and of the Z80 sound driver
KINDS = {f"{rom}.{part}" for rom in LIMITS for part in ("code", "data")}
EVIDENCE = {"OBSERVED", "SYNTHETIC", "REFERENCE_ONLY"}


def unique_fields(pairs):
    fields = {}
    for key, value in pairs:
        if key in fields:
            raise ValueError("Duplicate field: " + key)
        fields[key] = value
    return fields


def load(path=PATH):
    records, labels = {}, {}
    for line_no, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        row = json.loads(line, object_pairs_hook=unique_fields)
        where = f"{path.name}:{line_no}"
        if "handler" in row:
            address = int(row["handler"], 16)
            if (address in labels or address % 2 or not 0 <= address <= 0xffffff or
                    not isinstance(row.get("label"), str) or not row["label"]):
                raise ValueError(f"{where}: invalid or duplicate handler")
            labels[address] = row["label"]
            continue
        name, kind = row["id"], row["kind"]
        if not name or name in records:
            raise ValueError(f"{where}: duplicate or empty id {name}")
        if kind not in KINDS or row["evidence"] not in EVIDENCE:
            raise ValueError(f"{where}: invalid kind or evidence for {name}")
        limit = LIMITS[kind[:2]]
        if not 0 <= int(row["offset"], 16) <= limit - row["bytes"] < limit or not re.fullmatch("[0-9a-f]{64}", row["sha256"]):
            raise ValueError(f"{where}: invalid range or hash for {name}")
        records[name] = row
    if {r["kind"] for r in records.values()} != KINDS or not labels:
        raise ValueError("Missing registry sections")
    return records, labels


RECORDS, NATIVE_HANDLERS = load()


def spans(kind):
    return {name: (int(r["offset"], 16), r["bytes"], r["sha256"])
            for name, r in RECORDS.items() if r["kind"] == kind}


def evidence(kind):
    return {name: r["evidence"] for name, r in RECORDS.items() if r["kind"] == kind}
