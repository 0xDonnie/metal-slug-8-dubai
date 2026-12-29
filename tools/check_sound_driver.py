#!/usr/bin/env python3
"""Compare the native sound driver, the native YM2610 and the sound of native play with MAME, silently.

Takes recordings made with `tools/capture_sound_reference.py` (see CASES). Compared:
  * driver: the recorded commands and timer interrupts go to the translated Z80 driver. After every pass of its main loop its
    2 KiB of work RAM (without the stack) must equal the original's, and so must every register write, reply byte and random
    number. In the `random_` recordings the script also writes random values into the voices and tracks, in both, to take the
    driver where no song in the ROM takes it;
  * chip: the recorded register writes go to the native YM2610. Its sound must equal MAME's output to within -70 dB, about
    the rounding of the 16-bit samples, and it must report the same ended samples to the driver;
  * session: native play from the cartridge's start must send the same commands in the same order as the original. Times are
    not compared, because native play has no slowdown (docs/runtime-plan.md, "Timing finding"), except between the commands
    of the system ROM.
The recordings are made on demand under build/sound_reference/ and must not be committed. No sound device is opened.

  python tools/check_sound_driver.py                 everything
  python tools/check_sound_driver.py attract chip    these recordings only
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import struct
import subprocess
import sys

from audit_recomp import ROOT
from check_system_return import SCENES, input_script

RECORDINGS = ROOT / "build/sound_reference"
ROMS = ROOT / "ROM/extracted"
PLAY = SCENES["play"][0]
GAME = "1700:a:6,2200:right:30000"
# name: capture arguments, checks
CASES = {
    "attract": (["--frames", "9000"], ("driver", "chip", "session")),
    "songs": (["--sweep", "songs"], ("driver", "chip")),
    "effects": (["--sweep", "effects"], ("driver", "chip")),
    "random_songs": (["--sweep", "songs", "--pokes", "3"], ("driver",)),
    "random_effects": (["--sweep", "effects", "--pokes", "4"], ("driver",)),
    "chip": (["--sweep", "chip"], ("chip",)),
    "play": (["--frames", "5200", "--events", PLAY[PLAY.index("--events") + 1]], ("driver", "chip")),
    "logo_coin": (["--frames", "4700", "--events", "3900:coin1:6"], ("driver", "session")),
    "setup_coin": (["--frames", "4700", "--events", "4196:coin1:6"], ("driver", "session")),
    "gameover": (["--frames", "9100", "--events", f"1200:coin1:6,1310:start1:6,{GAME}"], ("driver", "session")),
}
STOP, JINGLE, RESET = 1, 2, 3
SYSTEM_COMMANDS = {STOP, JINGLE, RESET}
ATTRACT_START, TITLE_START = 720, 1215      # frames of the first root wait: native period 0 starts with the next VBlank


def record(name):
    if (RECORDINGS / name / "events.bin").is_file():
        return
    subprocess.run([sys.executable, str(ROOT / "tools/capture_sound_reference.py"), name, "--edges", *CASES[name][0]], check=True)


def original_commands(name, first):
    """[(frame, command)] that the 68000 wrote to the sound port from this frame on."""
    data, frame, commands = (RECORDINGS / name / "events.bin").read_bytes(), 0, []
    for kind, a, b, c, _ in struct.iter_unpack("<BBBBQ", data[:len(data) // 12 * 12]):
        if kind == 8:
            frame = a | b << 8 | c << 16
        elif kind == 7 and frame >= first:
            commands.append((frame, a))
    return commands


def native_commands(probe, mode, periods, script):
    run = subprocess.run([str(probe), "session", str(ROMS), mode, str(periods), script], capture_output=True, text=True)
    lines = [line.split() for line in run.stdout.splitlines()]
    if run.returncode or not lines or lines[-2][0] != "PERIODS" or lines[-2][-1] != "RUNNING":
        raise RuntimeError(f"native play stopped: {run.stdout[-300:]}{run.stderr}")
    return [(int(line[1]), int(line[2], 16)) for line in lines if line[0] == "COMMAND"]


def check_session(name, probe):
    if name == "gameover":
        # Start opens the mission menu of native play first, which costs two periods. From then on the two runs get their
        # inputs at different moments of the game, so only the way back to the system ROM and the restart are compared.
        script = input_script("1310:start1:1,1312:start1:6,1702:a:6,2202:right:30000", TITLE_START + 1)
        native = native_commands(probe, "boot", 9100 - TITLE_START, script)
        original = original_commands(name, TITLE_START + 1)
        native, original = ([c for i, c in enumerate(commands) if any(v == RESET for _, v in commands[:i + 1])]
                            for commands in (native[1:], original))
    else:
        first, script = ATTRACT_START + 1, "-"
        frames = int(CASES[name][0][1])
        original = original_commands(name, ATTRACT_START)
        if name != "attract":
            # The coin falls a fixed time after the logo's first command, which native play reaches earlier.
            logo = next(frame for frame, command in original if command == STOP)
            native_logo = next(p for p, command in native_commands(probe, "attract", 3000, "-") if command == STOP) + first
            coin, button, length = CASES[name][0][3].split(":")
            script = input_script(f"{int(coin) + native_logo - logo}:{button}:{length}", first)
            frames += native_logo - logo
        native = native_commands(probe, "attract", frames - first, script)
    count = min(len(native), len(original))
    same = next((i for i in range(count) if native[i][1] != original[i][1]), count)
    gaps = [(later[0][0] - before[0][0], later[1][0] - before[1][0]) for before, later in
            zip(list(zip(native, original))[:same], list(zip(native, original))[1:same])
            if before[0][1] in SYSTEM_COMMANDS and later[0][1] in SYSTEM_COMMANDS]
    good = same == count >= 5 and len(native) >= len(original) and all(a == b for a, b in gaps)
    return good, f"{same} of {len(original)} sound commands in the original's order, " \
                 f"{sum(a == b for a, b in gaps)} of {len(gaps)} gaps between system ROM commands exact"


def check(name, kind, probe):
    directory = str(RECORDINGS / name)
    if kind == "session":
        good, text = check_session(name, probe)
    else:
        command = ["replay", str(ROMS / "241-m1.m1")] if kind == "driver" else \
            ["synth", str(ROMS / "241-v1.v1"), str(ROMS / "241-v2.v2")]
        run = subprocess.run([str(probe), *command, directory], capture_output=True, text=True)
        good, text = run.returncode == 0, (run.stdout.strip().splitlines() or [run.stderr.strip()])[-1]
    return good, f"{'PASS' if good else 'FAIL'}  {name}, {kind}: {text.removeprefix('PASS').removeprefix('FAIL').strip()}"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("names", nargs="*", metavar="recording", help=", ".join(CASES))
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/sound_probe.exe")
    parser.add_argument("--jobs", type=int, default=4)
    args = parser.parse_args()
    if unknown := set(args.names) - set(CASES):
        parser.error("unknown recording: " + ", ".join(sorted(unknown)))
    names = args.names or list(CASES)
    with ThreadPoolExecutor(args.jobs) as pool:
        list(pool.map(record, names))
        results = [pool.submit(check, name, kind, args.probe) for name in names for kind in CASES[name][1]]
        good = True
        for result in results:
            passed, text = result.result()
            good &= passed
            print(text, flush=True)
    return 0 if good else 1


if __name__ == "__main__":
    raise SystemExit(main())
