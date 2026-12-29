#!/usr/bin/env python3
"""Merge corrected interrupt attribution into an aligned disposable lockstep capture.

All replays must match the same complete recording. All overlapping RAM, external inputs and
non-attribution interrupt fields must match; only an interrupt's placement ordinal (`@<ordinal>`)
and attributed actor address may differ. The output is restricted to build/ and is suitable for
check_frame_lockstep.py.
"""
import argparse
import json
from pathlib import Path

from audit_recomp import ROOT


def aligned_replay(path):
    manifest = json.loads((path / "manifest.json").read_text(encoding="utf-8"))
    comparison = json.loads((path / "comparison.json").read_text(encoding="utf-8"))
    if (manifest.get("mode") != "replay" or manifest.get("exit_code") != 0 or
            not manifest.get("trace_frame_lockstep") or
            manifest.get("input_sha256_before") != manifest.get("input_sha256_after") or
            comparison.get("first_mismatch_frame") is not None or
            comparison.get("compared_frames", 0) < comparison.get("recorded_frames", 1) or
            comparison.get("shared_screenshots", 0) < 1 or comparison.get("screenshot_mismatches")):
        raise ValueError(f"Replay is not fully aligned: {path}")
    return manifest


def rows(path):
    with (path / "mame.log").open(encoding="utf-8", errors="replace") as log:
        for line in log:
            if not line.startswith("LOCKSTEP "):
                continue
            fields = line.split()
            if len(fields) != 7 or len(fields[6]) != 0x20000:
                raise ValueError(f"Malformed lockstep row in {path}")
            yield int(fields[1]), line, fields


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original", type=Path)
    parser.add_argument("corrected", nargs="+", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    original = args.original.resolve()
    corrected_paths = [p.resolve() for p in args.corrected]
    output = args.output.resolve()
    build = (ROOT / "build").resolve()
    if output == build or not output.is_relative_to(build) or output == original or output in corrected_paths:
        raise ValueError("Output must be a separate directory inside build/")
    old_manifest = aligned_replay(original)
    replacements = {}
    for corrected in corrected_paths:
        new_manifest = aligned_replay(corrected)
        if old_manifest["input_sha256_before"] != new_manifest["input_sha256_before"]:
            raise ValueError("Replays use different input recordings")
        for n, line, fields in rows(corrected):
            replacements[n] = (line, fields)
    if not replacements:
        raise ValueError("Corrected capture contains no lockstep boundaries")
    seen, changed = set(), 0
    # Validate before writing anything, including every overlapping full work-RAM snapshot.
    for n, _, old in rows(original):
        if n not in replacements:
            continue
        new = replacements[n][1]
        if old[3:] != new[3:]:
            raise ValueError(f"Boundary {n}: RAM or external inputs differ")
        old_irqs, new_irqs = old[2].split("/"), new[2].split("/")
        if len(old_irqs) != len(new_irqs):
            raise ValueError(f"Boundary {n}: interrupt count differs")
        for a, b in zip(old_irqs, new_irqs):
            if a == b:
                continue
            left, right = a.split("|"), b.split("|")
            if (len(left) != 11 or len(right) != 11 or
                    left[0].split("@", 1)[0] != right[0].split("@", 1)[0] or
                    left[1:-2] != right[1:-2] or left[-1] != right[-1]):
                raise ValueError(f"Boundary {n}: interrupt fields other than actor/ordinal differ")
            changed += 1
        seen.add(n)
    if seen != set(replacements):
        raise ValueError("Corrected boundaries are not all present in the original capture")
    output.mkdir(parents=True, exist_ok=True)
    with (output / "mame.log").open("w", encoding="utf-8", newline="\n") as dest:
        for n, line, _ in rows(original):
            dest.write(replacements[n][0] if n in replacements else line)
    print(f"Merged {len(seen)} matching boundaries; updated {changed} interrupt attribution record(s).")


if __name__ == "__main__":
    main()
