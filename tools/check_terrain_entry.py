#!/usr/bin/env python3
"""Compare the native terrain-collision entry (P1 0x099D6A) with silent MAME.

`reference_terrain_entry.lua` samples calls of 0x099D6A in the attract sequence or (with `--replay`) a
Mission 1 replay made with `mission1_capture.py replay --trace-terrain-entry`. For each sample it records
work RAM at the routine's first write and after its final rts. `recomp_probe terrainentry` runs
`run_terrain_collision_entry_in_work_ram` on the entry image.

Compared: all 65,536 work-RAM bytes, except call-frame scratch below the caller's stack pointer and the
terrain solver scratch listed in DEAD_SCRATCH. The liveness mode of the sampler (`--liveness`) marks that
scratch stale after every 0x099D6A return and reports any read before the next write; such reads fail the
check. Calls whose solver path is not reconstructed (the native entry returns nullopt and writes nothing, e.g.
steps into wall cells 0x40/0x44 or marker cells 0x38/0x3C) are counted and reported, not compared. Bytes
written between an interrupt-vector fetch and its rte are excluded (the timer IRQ fires during
most calls and writes its own stack frame and IRQ-owned variables).
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT, audit
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS
from reference_environment import clean_reference_environment

STACK_SCRATCH = 0x400
# Solver scratch the native entry does not reproduce. Every byte is rewritten by the terrain routines before
# it is read again (see the liveness mode); 0x10C3B6+ are the dynamic terrain records and are compared.
# 0x10C366..0x10C367 are cleared by 0x098332 before every solve; 0x076EAE calls 0x098770 without setting D2/D3,
# which can leave bit 3 (0x0008) set via 0x09754C on an out-of-bounds dynamic lookup, never read outside the solver.
DEAD_SCRATCH = (set(range(0x10c366, 0x10c36e)) | set(range(0x10c37a, 0x10c3b0)) |
                set(range(0x10c3b4, 0x10c3b6)) | {0x10c516, 0x10c517})
# Reads that the liveness tap reports but that do not observe a stale value: read-modify-write instructions
# (clr/seq/ori read before writing on the 68000) and the extra word MOVEM.L fetches past its last register.
LIVENESS_FALSE_POSITIVES = {
    (0x10c35a, 0x099d2a), (0x10c37a, 0x098190), (0x10c37b, 0x098190), (0x10c37c, 0x098190),
    (0x10c37d, 0x098190), (0x10c39a, 0x098352), (0x10c39b, 0x098352), (0x10c39c, 0x098352),
    (0x10c39d, 0x098352), (0x10c39a, 0x098926), (0x10c39b, 0x098926), (0x10c366, 0x09754c),
    (0x10c367, 0x09754c),
}


def mame_command(args, temp, script):
    return [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
            "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
            "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
            "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script", str(script),
            "-autoboot_delay", "0"]


def capture(args, temp):
    env = clean_reference_environment()
    env["MSLUG_TERRAIN_ENTRY_EVERY"] = str(args.every)
    env["MSLUG_TERRAIN_ENTRY_LIMIT"] = str(args.limit)
    if args.liveness:
        env["MSLUG_TERRAIN_ENTRY_LIVENESS"] = "1"
    run = subprocess.run(mame_command(args, temp, ROOT / "tools/reference_terrain_entry.lua"), cwd=ROOT, env=env,
                         text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=1800, check=True)
    (ROOT / "build/terrain_entry.txt").write_text(run.stdout, encoding="utf-8")
    return run.stdout.splitlines()


def replay_lines(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_terrain_entry"):
        raise ValueError("Replay was not made with --trace-terrain-entry")
    return (replay / "mame.log").read_text(encoding="utf-8").splitlines()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--every", type=int, default=37, help="take every Nth call")
    parser.add_argument("--limit", type=int, default=40, help="calls to take")
    parser.add_argument("--liveness", action="store_true", help="also check that the excluded scratch is dead")
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-terrain-entry")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    p2 = ROOT / "ROM/extracted/241-p2.be.bin"
    probe = ROOT / "build/Release/recomp_probe.exe"
    audit(p1)
    with tempfile.TemporaryDirectory() as directory:
        temp = Path(directory)
        lines = replay_lines(args.replay) if args.replay else capture(args, temp)
        samples = [line.split()[1:] for line in lines if line.startswith("REFERENCE_TERRAIN_ENTRY ")]
        stale = set()
        for line in lines:
            if line.startswith("REFERENCE_TERRAIN_SCRATCH_READ "):
                address, pc = (int(x, 16) for x in line.split()[1:3])
                if address in DEAD_SCRATCH and (address, pc) not in LIVENESS_FALSE_POSITIVES:
                    stale.add((address, pc))
        if not samples:
            raise SystemExit("FAIL: no 0x099D6A calls were sampled")
        callers = {}
        interrupted = unsupported = 0
        for index, sp, a6, caller, foreign, before, after in samples:
            sp, a6 = int(sp, 16), int(a6, 16)
            irq = set() if foreign == "-" else {int(item.split(":")[0], 16) for item in foreign.split(";")}
            entry = temp / f"in_{index}.bin"
            out = temp / f"out_{index}.bin"
            entry.write_bytes(bytes.fromhex(before))
            run = subprocess.run([str(probe), "terrainentry", str(entry), str(p1), str(p2), f"{a6:x}", str(out)],
                                 text=True, capture_output=True)
            if run.returncode == 3:
                unsupported += 1
                print(f"UNSUPPORTED sample {index} caller {caller} a6 {a6:06x}")
                continue
            interrupted += bool(irq)
            if run.returncode != 0:
                raise SystemExit(f"FAIL: probe error on sample {index}: {run.stderr.strip()}")
            native = out.read_bytes()
            original = bytes.fromhex(after)
            mismatches = [0x100000 + i for i in range(0x10000)
                          if native[i] != original[i] and not (sp - STACK_SCRATCH <= 0x100000 + i < sp)
                          and 0x100000 + i not in DEAD_SCRATCH and 0x100000 + i not in irq]
            if mismatches:
                detail = " ".join(f"{m:06x}:{original[m - 0x100000]:02x}/{native[m - 0x100000]:02x}" for m in mismatches[:24])
                raise SystemExit(f"FAIL: sample {index} caller {caller} a6 {a6:06x} ({run.stdout.strip()}): {detail}")
            callers[caller] = callers.get(caller, 0) + 1
        if stale:
            detail = " ".join(f"{a:06x}@{pc:06x}" for a, pc in sorted(stale))
            raise SystemExit(f"FAIL: excluded scratch was read while stale: {detail}")
        compared = sum(callers.values())
        if not compared:
            raise SystemExit("FAIL: no sampled call was supported")
        by_caller = ", ".join(f"{c}x{n}" for c, n in sorted(callers.items()))
        liveness = " (liveness clean)" if args.liveness or any(l.startswith("REFERENCE_TERRAIN_SCRATCH_READ ") for l in lines) else ""
        print(f"PASS terrain entry 0x099D6A: {compared} calls matched on full work RAM{liveness}; "
              f"{interrupted} of them interrupted by an IRQ; {unsupported} rejected as unsupported solver paths; "
              f"callers {by_caller}")


if __name__ == "__main__":
    main()
