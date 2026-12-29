#!/usr/bin/env python3
"""Run native game frames from a captured start state and compare RAM, VRAM and pictures with MAME.

Takes a capture made with `tools/capture_display_reference.py NAME --boundary N --count M`. `display_probe frames` runs
the native frame runner with the interrupts of the capture's lockstep trace; the BIOS input block comes from the native
model (src/runtime/bios_system_io.cpp) instead of the trace. Checked for every frame or display period:
  * complete work RAM at each frame boundary, except the stack band and the terrain solver's dead scratch bytes;
  * VRAM at the end of each period, except MAME's own sprite lists at 0x8600..0x86FF;
  * the picture of each period, pixel by pixel.
A VBlank that interrupted an actor is applied after that actor, and register writes carry no beam position, so a period
in which game code was drawing can legitimately differ; those are reported separately.
"""
import argparse
from pathlib import Path
import subprocess

from audit_recomp import ROOT
from check_actor_dispatch import DEAD_SCRATCH
from check_display_renderer import WIDTH, differing_pixels

DISPLAY_HEADER = 36
VRAM_BYTES = 0x8800 * 2
SPRITE_LISTS = range(0x8600 * 2, 0x8700 * 2)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("capture", type=Path)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    args = parser.parse_args()
    capture = args.capture.resolve()
    words = (capture / "frames.txt").read_text(encoding="utf-8").split("\n", 1)[0].split()
    if words[0] != "boundary":
        raise ValueError("Not a --boundary capture")
    boundary, first_period = int(words[1]), int(words[3]) + 1
    for stale in capture.glob("chain*_*.bin"):
        stale.unlink()
    run = subprocess.run([str(args.probe.resolve()), "frames", str(ROOT / "ROM/extracted"), str(capture), str(boundary),
                          str(first_period)], capture_output=True, text=True)
    if run.returncode:
        raise RuntimeError(f"display_probe failed: {run.stderr.strip()}")

    frames = ram_exact = 0
    waits, period, end = set(), first_period, ""
    for line in run.stdout.splitlines():
        fields = line.split()
        if fields[0] != "FRAME":
            end = line
            continue
        frames += 1
        bad = [a for a in fields[5:] if int(a, 16) not in DEAD_SCRATCH]
        if bad:
            print(f"  frame {fields[1]}: {len(bad)} work-RAM bytes differ, first {bad[0]}")
        ram_exact += not bad
        period += int(fields[3])
        waits.add(period - 1)   # the last period of a frame: the game code had finished when it ended
    counts = {"settled": [0, 0, 0], "interrupted": [0, 0, 0]}
    for n in range(first_period, period):
        row = counts["settled" if n in waits else "interrupted"]
        pixels, following = capture / f"pixels_{n}.bin", capture / f"state_{n + 1}.bin"
        if not pixels.exists() or not following.exists():
            continue
        row[0] += 1
        native, mame = (capture / f"chainvram_{n}.bin").read_bytes(), following.read_bytes()
        mame = mame[DISPLAY_HEADER:DISPLAY_HEADER + VRAM_BYTES]
        bad = [k // 2 for k in range(0, VRAM_BYTES, 2) if native[k:k + 2] != mame[k:k + 2] and k not in SPRITE_LISTS]
        row[1] += not bad
        diff = differing_pixels((capture / f"chain_{n}.bin").read_bytes(), pixels.read_bytes())
        row[2] += not diff
        if diff or (bad and n in waits):
            print(f"  period {n}: {len(diff)} pixels differ" + (f" (first x={diff[0] % WIDTH} y={diff[0] // WIDTH})" if diff else "")
                  + f", {len(bad)} VRAM words differ" + (f" (first {bad[0]:04x})" if bad else ""))
    print(f"Native frames: {ram_exact}/{frames} match MAME's work RAM; run ended with: {end}")
    for name, (total, vram, picture) in counts.items():
        print(f"Display periods, {name}: {total}; VRAM exact {vram}, picture exact {picture}")
    if not frames or ram_exact != frames or counts["settled"][1] != counts["settled"][0]:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
