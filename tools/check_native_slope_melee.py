#!/usr/bin/env python3
"""Replay a native play report that encountered slope melee; no MAME or audio is used.

The start state and input script are user-supplied development captures. This regression is not a comparison with
original hardware or MAME, and requires the matching ROM and a built display_probe.
"""
import argparse
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('start', type=Path)
    parser.add_argument('inputs', type=Path)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    args = parser.parse_args()
    probe = args.probe.resolve()
    with tempfile.TemporaryDirectory(prefix='slope_melee_', dir=ROOT / 'build') as name:
        temp = Path(name)
        for periods in (2650, 2800):
            ram = temp / 'ram.bin'
            run = subprocess.run([str(probe), 'play', str(ROOT / 'ROM/extracted'), str(args.start.resolve()),
                                  str(periods), '@' + str(args.inputs.resolve()), str(temp / 'frame.bin'), str(ram)],
                                 check=True, capture_output=True, text=True, timeout=120)
            if f'PERIODS {periods} ' not in run.stdout or ' RUNNING' not in run.stdout:
                raise AssertionError(run.stdout)
            if periods == 2650:
                data = ram.read_bytes()
                if len(data) != 0x10000 or int.from_bytes(data[0x1494:0x1498], 'big') != 0x93B42 or not (data[0xE7DB] & 1):
                    raise AssertionError(f"Expected slope melee $093B42 and slot bit 0 at period 2650, "
                                         f"got handler ${data[0x1494:0x1498].hex()} and mask {data[0xE7DB:0xE7DC].hex()} "
                                         f"({len(data)} RAM bytes)")
        print('PASS: native slope melee at period 2650; running through period 2800.')


if __name__ == '__main__':
    main()
