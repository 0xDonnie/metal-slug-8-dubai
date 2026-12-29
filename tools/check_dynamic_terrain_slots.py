#!/usr/bin/env python3
"""Compare the dynamic terrain slot tick and attach/update (P1 0x0989BC..0x098A75) with silent MAME.

`reference_dynamic_terrain_slots.lua` samples natural calls in the attract sequence or (with
`--replay`) a Mission 1 replay made with `mission1_capture.py replay --trace-dynamic-slots`.
`recomp_probe dynslot` runs `tick_all_dynamic_terrain_slots_in_work_ram` (cooldowns and
refresh_motion for all 8 slots) or `attach_or_update_dynamic_terrain_slot_in_work_ram` with the
recorded A6 (actor), A0 (descriptor) and D0/D1 pixel offsets, both ending in refresh_motion.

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
               str(ROOT / "tools/reference_dynamic_terrain_slots.lua"), "-autoboot_delay", "0"]
    run = subprocess.run(command, cwd=ROOT, env=clean_reference_environment(), text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/dynamic_terrain_slots.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_DYNSLOT ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_dynamic_slots"):
        raise ValueError("Replay was not made with --trace-dynamic-slots")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_DYNSLOT ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-dynamic-slots")
    args = parser.parse_args()
    audit(ROOT / "ROM/extracted/241-p1.be.bin")
    probe = ROOT / "build/Release/recomp_probe.exe"
    kinds, stats = {}, {"changed": 0, "interrupted": 0, "foreign": 0, "foreign_diffs": 0, "decremented": 0,
                        "occupied": 0, "offsets": 0}
    with tempfile.TemporaryDirectory(prefix="mslug2_dynslot_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 8:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, kind, sp, call_args, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "dynslot", str(ram_in), kind, call_args, str(ram_out)],
                                 text=True, capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"Sample {index} ({kind}): native routine rejected the entry image")
            if kind == "tick":
                stats["decremented"] += int(run.stdout.split()[0])
                stats["occupied"] += sum(any(before[0xC3B6 + k * 0x2C + 0x26:0xC3B6 + k * 0x2C + 0x2A]) for k in range(8))
            elif call_args.split(":")[2:] != ["0", "0"]:
                stats["offsets"] += 1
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
                raise ValueError(f"Sample {index} ({kind}): {len(diffs)} work-RAM bytes differ: {detail}")
            kinds[kind] = kinds.get(kind, 0) + 1
            stats["interrupted"] += bool(split(vectors))
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print("PASS: " + ", ".join(f"{count} {kind}" for kind, count in sorted(kinds.items())) +
          f" calls matched complete work RAM outside call-stack scratch ({stats['changed']} changed bytes in total)")
    print(f"Ticks saw {stats['occupied']} occupied slots and decremented {stats['decremented']} cooldowns; "
          f"{stats['offsets']} attach/update calls had nonzero pixel offsets (entry 0x0989E6)")
    print(f"{stats['interrupted']} samples were interrupted: {stats['foreign']} work-RAM bytes written by interrupt "
          f"code ({stats['foreign_diffs']} differing) were excluded")


if __name__ == "__main__":
    main()
