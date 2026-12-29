#!/usr/bin/env python3
"""Compare the mission actor's per-frame routine (P1 0x08F95C and its callees) with silent MAME.

`reference_mission_frame.lua` samples natural calls in the attract sequence or (with `--replay`) a
Mission 1 replay made with `mission1_capture.py replay --trace-mission-frame`. `recomp_probe
missionframe` runs `run_mission_frame_in_work_ram` from each entry image with the recorded A6: input
latch 0x09F106, combat frame tick 0x077BA8, player HUD state 0x05D974, checkpoint tick 0x08FEFC,
actor category count 0x0906A4, ladder buffer clear 0x0873DA, the camera driver 0x08F980 (probe,
follow, tick, script) and, with a player present, the terrain slot tick 0x0989BC.

Compared: all 65,536 work-RAM bytes except call-frame scratch below the routine's return slot, and
every LSPC word and watchdog byte, in order. Writes made between an interrupt-vector fetch and the
rte that returns from it are interrupt timing and are excluded (reported).
"""
import argparse
import json
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT, audit, audit_p2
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
               str(ROOT / "tools/reference_mission_frame.lua"), "-autoboot_delay", "0"]
    env = clean_reference_environment()
    env["MSLUG_FRAME_EVERY"] = str(args.every)
    env["MSLUG_FRAME_LIMIT"] = str(args.limit)
    env["MSLUG_FRAME_SPECIAL_LIMIT"] = str(args.limit // 2)
    run = subprocess.run(command, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/mission_frame.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_MISSION_FRAME ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_mission_frame"):
        raise ValueError("Replay was not made with --trace-mission-frame")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_MISSION_FRAME ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--every", type=int, default=53)
    parser.add_argument("--limit", type=int, default=40)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-mission-frame")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    p2 = ROOT / "ROM/extracted/241-p2.be.bin"
    audit(p1)
    audit_p2(p2)
    probe = ROOT / "build/Release/recomp_probe.exe"
    stats = {"samples": 0, "active": 0, "lspc": 0, "watchdog": 0, "changed": 0, "interrupted": 0,
             "irq_writes": 0, "foreign": 0, "foreign_diffs": 0, "host": 0, "held": 0, "players": {}}
    coverage = [0] * 17
    with tempfile.TemporaryDirectory(prefix="mslug2_frame_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 9:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, a6, active, writes, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            reference, irq_writes = [], 0
            for entry in split(writes):
                address, data, mask, owner = entry.split(":")
                if owner == "i":
                    irq_writes += 1
                    continue
                if address != "300001" and mask != "ffff":
                    raise ValueError(f"Sample {index}: partial register write {entry}")
                reference.append(f"{address} {data}")
            ram_in, ram_out, writes_out = temp / "in.bin", temp / "out.bin", temp / "writes.txt"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "missionframe", str(ram_in), str(p1), str(p2), a6, str(ram_out), str(writes_out)],
                                 text=True, capture_output=True)
            if run.returncode == 3:
                stats["host"] += 1
                continue
            if run.returncode != 0:
                raise ValueError(f"Sample {index}: native interpreter rejected the entry image: {run.stdout.strip()}")
            fields = run.stdout.split()
            stats["players"][fields[0]] = stats["players"].get(fields[0], 0) + 1
            counts = [int(value) for value in fields[1:]]
            coverage = [a + b for a, b in zip(coverage, counts[:17])]
            stats["held"] += counts[17]
            native = writes_out.read_text(encoding="utf-8").splitlines()
            if native != reference:
                first = next((i for i in range(min(len(native), len(reference))) if native[i] != reference[i]),
                             min(len(native), len(reference)))
                raise ValueError(f"Sample {index}: hardware writes differ at {first} of {len(native)}/{len(reference)}: "
                                 f"native {native[first:first + 4]} reference {reference[first:first + 4]}")
            stats["lspc"] += sum(1 for w in reference if not w.startswith("300001"))
            stats["watchdog"] += sum(1 for w in reference if w.startswith("300001"))
            native_ram = bytearray(ram_out.read_bytes())
            excluded = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            stack = int(sp, 16) - 0x100000
            excluded |= set(range(max(0, stack - STACK_SCRATCH), stack + 4))
            foreign_only = {a for a in excluded if a >= stack + 4 or a < stack - STACK_SCRATCH}
            stats["foreign"] += len(foreign_only)
            stats["foreign_diffs"] += sum(native_ram[a] != after[a] for a in foreign_only)
            for address in excluded:
                native_ram[address] = after[address] = 0
            if native_ram != after:
                diffs = [i for i in range(len(after)) if native_ram[i] != after[i]]
                detail = ", ".join(f"{0x100000 + i:06x} n={native_ram[i]:02x} r={after[i]:02x}" for i in diffs[:8])
                raise ValueError(f"Sample {index}: {len(diffs)} work-RAM bytes differ: {detail}")
            stats["samples"] += 1
            stats["active"] += active == "1"
            stats["interrupted"] += bool(split(vectors))
            stats["irq_writes"] += irq_writes
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print(f"PASS: {stats['samples']} mission frames ({stats['active']} sampled near a player, vehicle or script change; "
          f"players present: {stats['players'].get('1', 0)}, absent: {stats['players'].get('0', 0)}) matched complete work RAM "
          f"outside call-stack scratch ({stats['changed']} changed bytes in total); "
          f"{stats['host']} frames reaching host-only camera commands were skipped")
    print(f"{stats['lspc']} LSPC words and {stats['watchdog']} watchdog bytes matched in order")
    print(f"{stats['interrupted']} samples were interrupted: {stats['irq_writes']} interrupt register writes and "
          f"{stats['foreign']} work-RAM bytes written by interrupt code ({stats['foreign_diffs']} differing) were excluded")
    print(f"Commands executed: " + ", ".join(f"{k * 4:02x}={v}" for k, v in enumerate(coverage) if v) +
          f"; held waits {stats['held']}")


if __name__ == "__main__":
    main()
