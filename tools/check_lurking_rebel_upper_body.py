#!/usr/bin/env python3
"""Replay an F6 capture and check that melee upper bodies track their parent actors.

This uses the user's local development recording, not a MAME reference capture.
"""
import argparse
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("capture", type=Path)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    args = parser.parse_args()
    capture = args.capture.resolve()
    report = (capture / "native_capture_report.txt").read_text(encoding="utf-8")
    periods = int(next(line.split(":", 1)[1] for line in report.splitlines() if line.startswith("Display periods:")))
    with tempfile.TemporaryDirectory(prefix="rebel_sprite_", dir=ROOT / "build") as directory:
        output = Path(directory)
        result = subprocess.run([str(args.probe.resolve()), "play", str(ROOT / "ROM/extracted"),
                                 next((name for name in ("boot", "attract", "machine") if f"Origin: {name}" in report), None) or str(capture / "native_capture_start.bin"),
                                 str(periods),
                                 "@" + str(capture / "native_capture_inputs.txt"),
                                 str(output / "pixels.bin"), str(output / "ram.bin")],
                                capture_output=True, text=True, check=True, timeout=120)
        if f"PERIODS {periods} " not in result.stdout or " RUNNING" not in result.stdout:
            raise AssertionError(result.stdout)
        ram = (output / "ram.bin").read_bytes()
        u32 = lambda address: int.from_bytes(ram[address - 0x100000:address - 0x100000 + 4], "big")
        matched = 0
        for actor in range(0x10168C, 0x105ACC, 0xA8):
            if u32(actor) != 0x0716E4:
                continue
            parent = u32(actor + 0x0C)
            if not 0x10168C <= parent < 0x105ACC or u32(parent) != 0x071334:
                continue
            matched += 1
            if u32(actor + 0x38) != parent + 0x28:
                raise AssertionError(f"child {actor:#x} has wrong motion parent")
            if u32(actor + 0x3C) != u32(parent + 0x3C) or u32(actor + 0x40) != u32(parent + 0x40):
                raise AssertionError(f"child {actor:#x} is not positioned at parent {parent:#x}")
        if matched < 1:
            raise AssertionError(f"No $0716E4 child with a $071334 parent at period {periods}. "
                                 f"Player handler ${u32(0x101494):06X}, capture {capture}")
        print(f"PASS: {matched} melee upper bodies track their parents at period {periods}.")


if __name__ == "__main__":
    main()
