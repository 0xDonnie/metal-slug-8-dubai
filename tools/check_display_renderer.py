#!/usr/bin/env python3
"""Compare the native reference renderer with MAME's pixels on captured display periods.

Takes capture directories made by tools/capture_display_reference.py (default: all with display periods). For each captured period
`display_probe render` draws MAME's VRAM, palettes and timed register writes natively; every pixel must match.
"""
import argparse
from pathlib import Path
import subprocess

from audit_recomp import ROOT

WIDTH, HEIGHT = 320, 224


def differing_pixels(native, reference):
    if len(native) != len(reference) or len(reference) != WIDTH * HEIGHT * 3:
        raise ValueError("Unexpected image size")
    if native == reference:
        return []
    return [k // 3 for k in range(0, len(reference), 3) if native[k:k + 3] != reference[k:k + 3]]


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("captures", type=Path, nargs="*")
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    args = parser.parse_args()
    captures = args.captures or sorted({p.parent for p in (ROOT / "build/display_reference").glob("*/pixels_*.bin")})
    if not captures:
        raise FileNotFoundError("No captures; run tools/capture_display_reference.py")
    failed = False
    for capture in captures:
        frames = sorted(int(p.stem.split("_")[1]) for p in capture.glob("pixels_*.bin"))
        if not frames:
            print(f"{capture.name}: no captured periods")
            failed = True
            continue
        subprocess.run([str(args.probe.resolve()), "render", str(ROOT / "ROM/extracted"), str(capture.resolve()),
                        *map(str, frames)], check=True)
        exact = 0
        for frame in frames:
            diff = differing_pixels((capture / f"native_{frame}.bin").read_bytes(),
                                    (capture / f"pixels_{frame}.bin").read_bytes())
            if not diff:
                exact += 1
                continue
            rows = sorted({k // WIDTH for k in diff})
            print(f"  {capture.name} frame {frame}: {len(diff)} pixels differ on {len(rows)} rows, "
                  f"first at x={diff[0] % WIDTH} y={diff[0] // WIDTH}")
        print(f"{capture.name}: {exact}/{len(frames)} display periods match MAME exactly")
        failed |= exact != len(frames)
    if failed:
        raise SystemExit(1)


if __name__ == "__main__":
    main()
