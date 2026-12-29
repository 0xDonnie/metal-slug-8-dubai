#!/usr/bin/env python3
"""Exercise a recorded-input Mission 1 run and a Continue without opening a window or audio device.

The selected recording and start capture must come from the same user-owned ROM. This is a functional
regression, not a frame-for-frame comparison with MAME: native runtime pacing may cause different gameplay.
"""
import argparse
import csv
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("capture", type=Path, help="display capture with start_<boundary>.bin and frames.txt")
    parser.add_argument("session", type=Path, help="Mission 1 recording directory")
    parser.add_argument("--continue-at", type=int, default=4900, help="period to press Start")
    parser.add_argument("--after", type=int, default=300, help="periods to run after pressing Start")
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    args = parser.parse_args()
    if args.continue_at < 1 or args.after < 3:
        parser.error("continue-at must be positive and after must be at least 3")
    header = (args.capture / "frames.txt").read_text(encoding="utf-8").splitlines()[0].split()
    if len(header) != 4 or header[0] != "boundary" or header[2] != "first_vblank":
        raise ValueError("Capture does not identify its start boundary and first VBlank")
    start_state = args.capture / f"start_{int(header[1])}.bin"
    first_frame = int(header[3]) + 1
    events, previous, last_period = [], None, -1
    with (args.session / "record/frames.csv").open(newline="", encoding="utf-8") as file:
        for row in csv.DictReader(file):
            period = int(row["frame"]) - first_frame
            if period < 0:
                continue
            last_period = period
            pad = ~int(row["joy1"], 16) & 0xFF
            if pad != previous:
                events.append((period, pad))
                previous = pad
    if not events or events[0][0] != 0 or last_period < args.continue_at + args.after - 1:
        raise ValueError("Recording does not cover the requested start and Continue interval")
    probe = args.probe.resolve()
    with tempfile.TemporaryDirectory(prefix="native_continue_", dir=ROOT / "build") as name:
        temp = Path(name)

        def run(periods, inputs):
            script = ",".join(inputs)
            run = subprocess.run([str(probe), "play", str(ROOT / "ROM/extracted"), str(start_state.resolve()),
                                  str(periods), script, str(temp / "frame.bin"), str(temp / "ram.bin")],
                                 capture_output=True, text=True, check=True, timeout=120)
            if " STOP " in run.stdout:
                raise RuntimeError(run.stdout.strip())
            if f"PERIODS {periods} " not in run.stdout or " RUNNING" not in run.stdout:
                raise RuntimeError(f"Unexpected play result: {run.stdout.strip()}")
            ram = (temp / "ram.bin").read_bytes()
            if len(ram) != 0x10000:
                raise ValueError("Unexpected work-RAM size")
            return ram

        base = [f"{period}:{pad:02x}" for period, pad in events if period < args.continue_at]
        before = run(args.continue_at, base)
        if before[0xFDB6] != 2:
            raise ValueError(f"Player is not waiting for Continue at period {args.continue_at}")
        pad = next(pad for period, pad in reversed(events) if period <= args.continue_at)
        release_pad = next(pad for period, pad in reversed(events) if period <= args.continue_at + 2)
        after = [(period, f"{period}:{value:02x}") for period, value in events
                 if period < args.continue_at + args.after and period not in (args.continue_at, args.continue_at + 2)]
        after += [(args.continue_at, f"{args.continue_at}:{pad:02x}:01"),
                  (args.continue_at + 2, f"{args.continue_at + 2}:{release_pad:02x}:00")]
        resumed = run(args.continue_at + args.after, [entry for _, entry in sorted(after)])
        handler = int.from_bytes(resumed[0x1494:0x1498], "big")
        if resumed[0xFDB6] != 1 or handler in (0, 0x214A):
            raise ValueError(f"Player did not resume: status={resumed[0xFDB6]}, handler=0x{handler:06X}")
        print(f"PASS: Continue at period {args.continue_at}; player active after {args.after} more periods "
              f"(handler 0x{handler:06X}).")


if __name__ == "__main__":
    main()
