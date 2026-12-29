#!/usr/bin/env python3
"""Compare the player HUD state tick (P1 0x05D974..0x05DA45) with silent MAME.

`reference_player_hud.lua` samples natural calls in the attract sequence or (with `--replay`) a
Mission 1 replay made with `mission1_capture.py replay --trace-player-hud`. `recomp_probe playerhud`
runs `tick_player_hud_state_in_work_ram` (frame counter, 600-frame flags and the per-player pose
records chosen through the vehicle kind 0x0D4320 and pose selector 0x05E9A6).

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
               str(ROOT / "tools/reference_player_hud.lua"), "-autoboot_delay", "0"]
    run = subprocess.run(command, cwd=ROOT, env=clean_reference_environment(), text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/player_hud.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_PLAYER_HUD ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_player_hud"):
        raise ValueError("Replay was not made with --trace-player-hud")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_PLAYER_HUD ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-player-hud")
    args = parser.parse_args()
    audit(ROOT / "ROM/extracted/241-p1.be.bin")
    probe = ROOT / "build/Release/recomp_probe.exe"
    poses, stats = {}, {"special": 0, "changed": 0, "interrupted": 0, "foreign": 0, "foreign_diffs": 0, "empty": 0}
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    with tempfile.TemporaryDirectory(prefix="mslug2_hud_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 7:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, special, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "playerhud", str(p1), str(ram_in), str(ram_out)], text=True, capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"Sample {index}: native routine rejected the entry image")
            for player, pose in enumerate(run.stdout.split()):
                record = after[0x5CC6 + player * 8:0x5CCE + player * 8]
                if record[:4] == b"\x80\x00\x80\x00":
                    stats["empty"] += 1
                else:
                    poses[pose] = poses.get(pose, 0) + 1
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
                raise ValueError(f"Sample {index}: {len(diffs)} work-RAM bytes differ: {detail}")
            stats["special"] += special == "1"
            stats["interrupted"] += bool(split(vectors))
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print(f"PASS: {len(rows)} player HUD ticks ({stats['special']} with a vehicle or timer flag) matched complete work RAM "
          f"outside call-stack scratch ({stats['changed']} changed bytes in total)")
    print("Pose records copied by pose index: " + (", ".join(f"{k}={v}" for k, v in sorted(poses.items())) or "none") +
          f"; {stats['empty']} empty records")
    print(f"{stats['interrupted']} samples were interrupted: {stats['foreign']} work-RAM bytes written by interrupt "
          f"code ({stats['foreign_diffs']} differing) were excluded")

if __name__ == "__main__":
    main()
