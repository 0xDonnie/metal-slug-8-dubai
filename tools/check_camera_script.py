#!/usr/bin/env python3
"""Compare the camera tick tail (P1 0x09B382..0x09B3F7: camera script interpreter) with silent MAME.

`reference_stage_camera_script.lua` samples natural calls in the attract sequence or (with
`--replay`) a Mission 1 replay made with `mission1_capture.py replay --trace-camera-script`,
preferring calls that run more than a held wait. `recomp_probe camerascript` runs
`run_stage_camera_script_in_work_ram` from each entry image: the 0x10F000 checks, the command
interpreter at 0x09B3B2 with its natively translated commands (palette fade list 0x085E56, layer
setup 0x096A74, layer position 0x096B12, full redraw 0x096ED0, enable 0x096842, hide 0x09684A,
LSPC auto-animation speed 0x000D5E, path waits via 0x09AE2A, raster shimmer install 0x0537D6), then the
four-layer streaming at 0x09B3C6. Calls that reach a host-only path (other function pointers in
command 0x20, the player probe of command 0x34) are counted and skipped.

Compared: all 65,536 work-RAM bytes except call-frame scratch below the entry SP, and every
LSPC word and watchdog byte written by translated PCs, in order. Interrupts that arrive during a
call are hardware timing; their register writes (by PC) and work-RAM bytes are excluded.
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
RANGES = [(0x09B382, 0x09B663), (0x09AE2A, 0x09AE3B), (0x09B052, 0x09B131), (0x085E56, 0x085EC7), (0x000D5E, 0x000D91),
          (0x096A74, 0x096AA9), (0x096B12, 0x096B3D), (0x002EDA, 0x002F45), (0x096ED0, 0x096F35), (0x0966F4, 0x09679F),
          (0x096C62, 0x096E7B), (0x096842, 0x096A73), (0x096F36, 0x09701B), (0x0537D6, 0x0537EB)]


def in_routine(pc):
    return any(low <= pc <= high for low, high in RANGES)


def split(field):
    return [] if field == "-" else field.split(";")


def capture(args, temp):
    command = [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
               "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
               "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
               "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script",
               str(ROOT / "tools/reference_stage_camera_script.lua"), "-autoboot_delay", "0"]
    env = clean_reference_environment()
    env["MSLUG_SCRIPT_EVERY"] = str(args.every)
    env["MSLUG_SCRIPT_LIMIT"] = str(args.limit)
    env["MSLUG_SCRIPT_SPECIAL_LIMIT"] = str(args.limit * 2 // 3)
    run = subprocess.run(command, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE,
                         stderr=subprocess.STDOUT, timeout=900, check=True)
    (ROOT / "build/camera_script.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_CAMERA_SCRIPT ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_camera_script"):
        raise ValueError("Replay was not made with --trace-camera-script")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_CAMERA_SCRIPT ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=60)
    parser.add_argument("--every", type=int, default=13)
    parser.add_argument("--limit", type=int, default=60)
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-camera-script")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    p2 = ROOT / "ROM/extracted/241-p2.be.bin"
    audit(p1)
    audit_p2(p2)
    probe = ROOT / "build/Release/recomp_probe.exe"
    stats = {"samples": 0, "active": 0, "lspc": 0, "watchdog": 0, "changed": 0, "interrupted": 0,
             "irq_writes": 0, "foreign": 0, "foreign_diffs": 0, "host": 0, "held": 0}
    coverage = [0] * 17
    with tempfile.TemporaryDirectory(prefix="mslug2_camscript_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if not rows:
            raise ValueError("No calls were sampled")
        for row in rows:
            if len(row) != 8:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, active, writes, vectors, foreign, before_hex, after_hex = row
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            reference, irq_writes = [], 0
            for entry in split(writes):
                address, data, mask, pc = entry.split(":")
                if not in_routine(int(pc, 16)):
                    irq_writes += 1
                    continue
                if address != "300001" and mask != "ffff":
                    raise ValueError(f"Sample {index}: partial register write {entry}")
                reference.append(f"{address} {data}")
            ram_in, ram_out, writes_out = temp / "in.bin", temp / "out.bin", temp / "writes.txt"
            ram_in.write_bytes(before)
            run = subprocess.run([str(probe), "camerascript", str(ram_in), str(p1), str(p2), str(ram_out), str(writes_out)],
                                 text=True, capture_output=True)
            if run.returncode == 3:
                stats["host"] += 1
                continue
            if run.returncode != 0:
                raise ValueError(f"Sample {index}: native interpreter rejected the entry image: {run.stdout.strip()}")
            counts = [int(value) for value in run.stdout.split()]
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
            stats["active"] += active == "1"
            stats["interrupted"] += bool(split(vectors))
            stats["irq_writes"] += irq_writes
            stats["changed"] += sum(before[i] != after[i] for i in range(len(after)))
    print(f"PASS: {stats['samples']} camera script calls ({stats['active']} doing more than a held wait) matched "
          f"complete work RAM outside call-stack scratch ({stats['changed']} changed bytes in total); "
          f"{stats['host']} calls reaching host-only commands were skipped")
    print(f"{stats['lspc']} LSPC words and {stats['watchdog']} watchdog bytes matched in order")
    print(f"{stats['interrupted']} samples were interrupted: {stats['irq_writes']} interrupt register writes and "
          f"{stats['foreign']} work-RAM bytes written by interrupt code ({stats['foreign_diffs']} differing) were excluded")
    print(f"Commands executed: " + ", ".join(f"{k * 4:02x}={v}" for k, v in enumerate(coverage) if v) +
          f"; held waits {stats['held']}")


if __name__ == "__main__":
    main()
