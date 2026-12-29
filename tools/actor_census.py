#!/usr/bin/env python3
"""Summarize the actor-handler census of a Mission 1 replay made with `--trace-actor-census`.

The census (`reference_actor_census.lua`) walks the frame loop's actor list once per frame and counts
actors per handler address. This reports, for the whole run, how many actor-frames each handler had and
whether that handler is natively dispatchable: its address is one of the handler entry points listed in
NATIVE_HANDLERS (routines a native frame loop can call). It is a planning measure of how much of Mission 1's
per-frame actor work is native, not a verification.
"""
import argparse
import json
from pathlib import Path

from audit_recomp import ROUTINES

from recomp_registry import NATIVE_HANDLERS


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--replay", type=Path, required=True)
    parser.add_argument("--top", type=int, default=30)
    args = parser.parse_args()
    manifest = json.loads((args.replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_actor_census"):
        raise ValueError("Replay was not made with --trace-actor-census")
    lines = (args.replay / "mame.log").read_text(encoding="utf-8").splitlines()
    start = max(i for i, line in enumerate(lines) if line.startswith("ACTOR_CENSUS_BEGIN"))
    frames = int(lines[start].split()[1])
    rows = []
    for line in lines[start + 1:]:
        if line.startswith("ACTOR_CENSUS_END"):
            break
        _, handler, count, seen, first = line.split()
        rows.append((int(handler, 16), int(count), int(seen), int(first)))
    rows.sort(key=lambda row: -row[1])
    total = sum(row[1] for row in rows)
    native = sum(row[1] for row in rows if row[0] in NATIVE_HANDLERS)
    print(f"{frames} frames, {len(rows)} distinct handler addresses, {total} actor-frames; "
          f"natively dispatchable: {native} ({100 * native / total:.1f}%)")
    for handler, count, seen, first in rows[:args.top]:
        spans = [name for name, (offset, length, _) in ROUTINES.items() if offset <= handler < offset + length]
        label = NATIVE_HANDLERS.get(handler, "")
        print(f"{handler:06x} {count:7d} in {seen:6d} frames (first {first:6d}) "
              f"{'NATIVE ' + label if label else ''}{' spans: ' + ','.join(spans)[:50] if spans and not label else ''}")


if __name__ == "__main__":
    main()
