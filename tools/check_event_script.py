#!/usr/bin/env python3
"""Compare mission event-script actor dispatches (P1 0x0906D6..0x090E43) with silent MAME.

`reference_event_script.lua` samples frame-loop dispatches of the script actors (handlers 0x0906D6,
0x0906E0, 0x090B82, 0x090B98) in the attract sequence or (with `--replay`) a Mission 1 replay made with
`mission1_capture.py replay --trace-event-script`, preferring dispatches about to do more than wait.
`recomp_probe eventscript` runs `run_event_script_actor_in_work_ram` from each entry image.

Compared: all 65,536 work-RAM bytes after control returns to the frame loop at 0x002472, except
call-frame scratch below the dispatch SP and bytes written between an interrupt-vector fetch and its
rte; the resume A6 the frame loop continues from; and that no LSPC register is written outside
interrupts (the script code writes none).
"""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT, audit
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS
from reference_environment import clean_reference_environment

STACK_SCRATCH = 0x400


def split(field):
    return [] if field == "-" else field.split(";")


def capture(args, temp):
    command = [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
               "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
               "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
               "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script",
               str(ROOT / "tools/reference_event_script.lua"), "-autoboot_delay", "0"]
    run = subprocess.run(command, cwd=ROOT, env=clean_reference_environment(), text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=1800, check=True)
    (ROOT / "build/event_script.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_EVENT_SCRIPT ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_event_script"):
        raise ValueError("Replay was not made with --trace-event-script")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_EVENT_SCRIPT ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-event-script")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    audit(p1)
    probe = ROOT / "build/Release/recomp_probe.exe"
    handlers, totals = {}, {"special": 0, "despawned": 0, "spawned": 0, "forks": 0, "random": 0, "immediates": 0,
                            "released": 0, "changed": 0, "interrupted": 0, "foreign": 0, "foreign_diffs": 0}
    with tempfile.TemporaryDirectory(prefix="mslug2_event_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No dispatches were sampled")
        for row in rows:
            if len(row) != 11:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, a6, handler, resume, special, writes, vectors, foreign, before_hex, after_hex = row
            if any(entry.split(":")[3] != "i" for entry in split(writes)):
                raise ValueError(f"Sample {index}: the script wrote an LSPC register outside an interrupt")
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "eventscript", str(ram_in), str(p1), a6, str(ram_out)], text=True,
                                 capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"Sample {index} (handler {handler}, A6 {a6}): native routine rejected the entry image")
            native_resume, despawned, spawned, forks, random, immediates, released = run.stdout.split()
            if int(native_resume, 16) != int(resume, 16):
                raise ValueError(f"Sample {index}: resume A6 native {native_resume} reference {resume}")
            native = bytearray(ram_out.read_bytes())
            excluded = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            stack = int(sp, 16) - 0x100000
            excluded |= set(range(max(0, stack - STACK_SCRATCH), stack))
            foreign_only = {a for a in excluded if a >= stack or a < stack - STACK_SCRATCH}
            totals["foreign"] += len(foreign_only)
            totals["foreign_diffs"] += sum(native[a] != after[a] for a in foreign_only)
            for address in excluded:
                native[address] = after[address] = 0
            if native != after:
                diffs = [i for i in range(len(after)) if native[i] != after[i]]
                detail = ", ".join(f"{0x100000 + i:06x} n={native[i]:02x} r={after[i]:02x}" for i in diffs[:8])
                raise ValueError(f"Sample {index} (handler {handler}, A6 {a6}): {len(diffs)} work-RAM bytes differ: {detail}")
            handlers[handler] = handlers.get(handler, 0) + 1
            totals["special"] += special == "1"
            totals["despawned"] += despawned == "1"
            for key, value in (("spawned", spawned), ("forks", forks), ("random", random), ("immediates", immediates),
                               ("released", released)):
                totals[key] += int(value)
            totals["interrupted"] += bool(split(vectors))
            totals["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print(f"PASS: {len(rows)} event-script dispatches (" + ", ".join(f"{h}: {c}" for h, c in sorted(handlers.items())) +
          f"; {totals['special']} about to do more than wait) matched complete work RAM and the resume A6 "
          f"({totals['changed']} changed bytes in total)")
    print(f"Waits released {totals['released']}, immediates run {totals['immediates']}, actors spawned {totals['spawned']}, "
          f"sub-scripts forked {totals['forks']}, random draws {totals['random']}, despawns {totals['despawned']}")
    print(f"{totals['interrupted']} samples were interrupted: {totals['foreign']} work-RAM bytes written by interrupt "
          f"code ({totals['foreign_diffs']} differing) were excluded")


if __name__ == "__main__":
    main()
