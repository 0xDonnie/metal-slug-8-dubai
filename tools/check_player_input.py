#!/usr/bin/env python3
"""Compare the player input latch (P1 0x09F106) and actor category count (P1 0x0906A4) with silent MAME.

`reference_player_input.lua` samples natural calls in the attract sequence or (with `--replay`) a
Mission 1 replay made with `mission1_capture.py replay --trace-player-input`. `recomp_probe inputlatch`
runs `latch_player_inputs_in_work_ram` (including any installed override function) and
`recomp_probe actorcategories` runs `count_actor_categories_in_work_ram` with the recorded A6.

Compared: all 65,536 work-RAM bytes at the closing rts, except call-frame scratch below the entry SP
and bytes written by interrupts that arrived mid-call (reported).
"""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT, audit
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS
from reference_environment import clean_reference_environment

STACK_SCRATCH = 0x100


def split(field):
    return [] if field == "-" else field.split(";")


def capture(args, temp):
    command = [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
               "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
               "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
               "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script",
               str(ROOT / "tools/reference_player_input.lua"), "-autoboot_delay", "0"]
    run = subprocess.run(command, cwd=ROOT, env=clean_reference_environment(), text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/player_input.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_PLAYER_INPUT ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_player_input"):
        raise ValueError("Replay was not made with --trace-player-input")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_PLAYER_INPUT ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-player-input")
    args = parser.parse_args()
    audit(ROOT / "ROM/extracted/241-p1.be.bin")
    probe = ROOT / "build/Release/recomp_probe.exe"
    kinds, overrides, stats = {}, {}, {"changed": 0, "interrupted": 0, "foreign": 0, "foreign_diffs": 0, "visited": 0,
                                     "pressed": 0}
    with tempfile.TemporaryDirectory(prefix="mslug2_input_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 8:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, kind, sp, arg, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            command = [str(probe), "inputlatch", str(ram_in), str(ram_out)] if kind == "latch" else \
                [str(probe), "actorcategories", str(ram_in), arg, str(ram_out)]
            run = subprocess.run(command, text=True, capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"Sample {index} ({kind} {arg}): native routine rejected the entry image")
            if kind == "latch":
                for target in arg.split(":"):
                    if target != "0":
                        overrides[target] = overrides.get(target, 0) + 1
                stats["pressed"] += any(after[0xE7D6:0xE7D8]) or any(after[0xE7DC:0xE7DE])
            else:
                stats["visited"] += int(run.stdout.split()[0])
            native = bytearray(ram_out.read_bytes())
            excluded = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            stack = int(sp, 16) - 0x100000
            excluded |= set(range(max(0, stack - STACK_SCRATCH), stack))
            foreign_only = {a for a in excluded if a >= stack or a < stack - STACK_SCRATCH}
            stats["foreign"] += len(foreign_only)
            stats["foreign_diffs"] += sum(native[a] != after[a] for a in foreign_only)
            for address in excluded:
                native[address] = after[address] = 0
            if native != after:
                diffs = [i for i in range(len(after)) if native[i] != after[i]]
                detail = ", ".join(f"{0x100000 + i:06x} n={native[i]:02x} r={after[i]:02x}" for i in diffs[:8])
                raise ValueError(f"Sample {index} ({kind} {arg}): {len(diffs)} work-RAM bytes differ: {detail}")
            kinds[kind] = kinds.get(kind, 0) + 1
            stats["interrupted"] += bool(split(vectors))
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print("PASS: " + ", ".join(f"{count} {kind}" for kind, count in sorted(kinds.items())) +
          f" calls matched complete work RAM outside call-stack scratch ({stats['changed']} changed bytes in total)")
    print(f"Latch calls with an override installed: " +
          (", ".join(f"{target}={count}" for target, count in sorted(overrides.items())) or "none") +
          f"; {stats['pressed']} latched a new press; category counts walked {stats['visited']} actors")
    print(f"{stats['interrupted']} samples were interrupted: {stats['foreign']} work-RAM bytes written by interrupt "
          f"code ({stats['foreign_diffs']} differing) were excluded")

if __name__ == "__main__":
    main()
