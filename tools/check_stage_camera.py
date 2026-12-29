#!/usr/bin/env python3
"""Compare the stage camera tick (P1 0x09B228..0x09B381) with silent MAME.

`reference_stage_camera.lua` samples natural calls in the attract sequence or (with `--replay`)
a Mission 1 replay made with `mission1_capture.py replay --trace-stage-camera`, sampling calls
with shake, auto-scroll, layer overrides or a progress limit more often. `recomp_probe cameratick`
runs `tick_stage_camera_layers_in_work_ram` from each entry image with the recorded D0/D1:
auto-scroll substitution, follow and clamp (0x09AE3C with 0x09AFE6/0x09B052), per-layer parallax
(0x096AEA, advance_motion 0x002F4A/0x002EDA) and shake decay (0x09B146).

Compared: all 65,536 work-RAM bytes at the 0x10F000 read at 0x09B382, except call-frame scratch
below the entry SP and bytes written by interrupts that arrived mid-call (reported).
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
CAMERA = 0x8000


def split(field):
    return [] if field == "-" else field.split(";")


def capture(args, temp):
    command = [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
               "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
               "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
               "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script",
               str(ROOT / "tools/reference_stage_camera.lua"), "-autoboot_delay", "0"]
    env = clean_reference_environment()
    env["MSLUG_CAMERA_EVERY"] = str(args.every)
    env["MSLUG_CAMERA_LIMIT"] = str(args.limit)
    run = subprocess.run(command, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/stage_camera.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_STAGE_CAMERA ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_stage_camera"):
        raise ValueError("Replay was not made with --trace-stage-camera")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_STAGE_CAMERA ")]


def u32(image, offset):
    return int.from_bytes(image[offset:offset + 4], "big")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=60)
    parser.add_argument("--every", type=int, default=7)
    parser.add_argument("--limit", type=int, default=80)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-stage-camera")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    audit(p1)
    probe = ROOT / "build/Release/recomp_probe.exe"
    stats = {"samples": 0, "special": 0, "moved": 0, "shake": 0, "auto": 0, "override": 0, "limit": 0,
             "clamped_x": 0, "clamped_y": 0, "progress": 0, "changed": 0, "interrupted": 0, "foreign": 0,
             "foreign_diffs": 0}
    modes = {}
    with tempfile.TemporaryDirectory(prefix="mslug2_camera_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 9:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, d0, d1, special, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "cameratick", str(ram_in), d0, d1, str(ram_out)],
                                 text=True, capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"Sample {index}: native camera tick rejected the entry image")
            mode, progress, limit, clamped_x, clamped_y = run.stdout.split()
            modes[mode] = modes.get(mode, 0) + 1
            native_ram = bytearray(ram_out.read_bytes())
            excluded = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            stack = int(sp, 16) - 0x100000
            excluded |= set(range(max(0, stack - STACK_SCRATCH), stack))
            foreign_only = {a for a in excluded if a >= stack or a < stack - STACK_SCRATCH}
            stats["foreign"] += len(foreign_only)
            stats["foreign_diffs"] += sum(native_ram[a] != after[a] for a in foreign_only)
            for address in excluded:
                native_ram[address] = after[address] = 0
            if native_ram != after:
                diffs = [i for i in range(len(after)) if native_ram[i] != after[i]]
                detail = ", ".join(f"{0x100000 + i:06x} n={native_ram[i]:02x} r={after[i]:02x}" for i in diffs[:8])
                raise ValueError(f"Sample {index}: {len(diffs)} work-RAM bytes differ: {detail}")
            stats["samples"] += 1
            stats["special"] += special == "1"
            stats["moved"] += before[CAMERA + 0x6790:CAMERA + 0x6798] != after[CAMERA + 0x6790:CAMERA + 0x6798]
            stats["shake"] += u32(before, CAMERA + 0x67D2) != 0
            stats["auto"] += before[CAMERA + 0x675C] != 0
            stats["override"] += any(before[CAMERA + 0x6758:CAMERA + 0x675C])
            stats["limit"] += u32(before, CAMERA + 0x67BE) != 0xFFFFFFFF
            stats["progress"] += u32(before, CAMERA + 0x67A0) != u32(after, CAMERA + 0x67A0)
            stats["clamped_x"] += clamped_x == "1"
            stats["clamped_y"] += clamped_y == "1"
            stats["interrupted"] += bool(split(vectors))
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print(f"PASS: {stats['samples']} camera ticks matched complete work RAM outside call-stack scratch "
          f"({stats['changed']} changed bytes in total)")
    print(f"Paths: camera moved {stats['moved']}, progress advanced {stats['progress']}, clamped x {stats['clamped_x']} / "
          f"y {stats['clamped_y']}, shake {stats['shake']}, auto-scroll {stats['auto']}, layer overrides "
          f"{stats['override']}, progress limit {stats['limit']}; path modes " +
          ", ".join(f"{mode}: {count}" for mode, count in sorted(modes.items())))
    print(f"{stats['interrupted']} samples were interrupted: {stats['foreign']} work-RAM bytes written by interrupt "
          f"code ({stats['foreign_diffs']} differing) were excluded")


if __name__ == "__main__":
    main()
