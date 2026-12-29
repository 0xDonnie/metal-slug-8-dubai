#!/usr/bin/env python3
"""Record the Z80 sound driver and MAME's mixed output, silently (tools/reference_sound.lua describes the files).

Plays the cartridge from power-on with scripted coins and buttons for --frames video frames. MAME opens no sound device;
it writes its output to out.wav at the sound chip's own rate. Everything goes to the disposable directory
build/sound_reference/<name>/ and must never be committed.

  python tools/capture_sound_reference.py attract --frames 6000
  python tools/capture_sound_reference.py play --frames 5000 --events 1200:coin1:6,2580:start1:6
  python tools/capture_sound_reference.py songs --sweep songs
  python tools/capture_sound_reference.py pickup --session build/session.txt --from 12000 --to 12900
"""
import argparse
from pathlib import Path
import subprocess

from audit_recomp import ROOT
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS, check_roms
from reference_environment import clean_reference_environment

OUTPUT = ROOT / "build/sound_reference"


FIRST = 800         # frame: the cartridge has set its sound queue up


def sweep(kind, length=1200, part=0, parts=1):
    """The commands that play everything in the ROM once: {frame: command}, and the number of frames. With `parts`, only every
    so many-th song, for long recordings side by side."""
    rom = (ROOT / "ROM/extracted/241-m1.m1").read_bytes()
    pointer = lambda at: int.from_bytes(rom[at:at + 3], "little")

    def entries(root):
        # A table ends where the next one or the first song or effect begins. What follows is no sound: some of it even
        # hangs the original driver.
        table = pointer(root)
        begins = [pointer(at) for at in (0x84, 0x88, 0x8C)] + [pointer(pointer(at)) for at in (0x84, 0x88)]
        end = min(at for at in begins if at > table)
        return [0x20 + i for i in range((end - table) // 4) if pointer(table + 4 * i)]

    plan, frame = {}, FIRST
    if kind == "songs":
        for number in entries(0x84)[part::parts]:
            plan.update({frame: 0x00, frame + 1: number})
            frame += length
        if parts > 1:
            return plan, frame
        # Tempo, fades and stops, on the first song.
        for codes in ((0x00, 0x21), (0x07, 0x60, 0x08, 0x40), (0x08, 0x20), (0x0B, 0x50), (0x0A, 0x30), (0x09, 0x30, 0x00, 0x22),
                      (0x0B, 0x28), (0x05,), (0x00, 0x23), (0x11, 0x21), (0x06,), (0x04,), (0x02,)):
            plan.update({frame + i: code for i, code in enumerate(codes)})
            frame += 240
    else:
        for bank, root in ((0x10, 0x88), (0x11, 0x8C)):
            for number in entries(root):
                plan.update({frame: bank, frame + 1: number})
                frame += 45
        # Stop one effect by its number, then the coin sound.
        plan.update({frame: 0x10, frame + 1: 0x21, frame + 20: 0x0C, frame + 21: 0x10, frame + 22: 0x21, frame + 40: 0x0F})
        frame += 200
    return plan, frame


def chip_test():
    """Square waves and noise on their own, written to the chip after command 1 has stopped the game's driver."""
    frame, plan = 320, {}
    commands = {300: 0x03, 310: 0x01}

    def step(length, *writes):
        nonlocal frame
        plan[frame] = [(0, reg, value) for reg, value in writes]
        frame += length

    for level in range(1, 16):              # every level of a slow tone on the first channel
        step(12, (0, 0x00), (1, 0x02), (7, 0x3E), (8, level), (9, 0), (10, 0))
    for channel in range(3):                # each channel alone, then two and three together
        step(12, (channel * 2, 0x40 + 0x35 * channel), (channel * 2 + 1, 0), (7, 0x3F ^ (1 << channel)),
             *((8 + i, 12 if i == channel else 0) for i in range(3)))
    step(12, (7, 0x3C), (8, 15), (9, 13), (10, 0))
    step(12, (7, 0x38), (8, 15), (9, 15), (10, 15))
    step(12, (7, 0x3F), (8, 9), (9, 0), (10, 0))     # neither tone nor noise: a constant level
    for period in (0, 1, 2, 3, 7, 0x10, 0x1F):       # noise, alone and with a tone
        step(12, (6, period), (7, 0x37), (8, 14))
        step(12, (7, 0x36))
    for period in (0, 1, 2, 3, 5):                   # the highest tones
        step(12, (0, period), (1, 0), (7, 0x3E), (8, 14))
    step(12, (8, 0))
    return commands, plan, frame


def capture(name, frames, events="", commands=None, registers=None, mame=DEFAULT_MAME, rompath=DEFAULT_ROMS, edges=False, pokes=None):
    check_roms(rompath)
    out = OUTPUT / name
    if out.exists():
        raise SystemExit(f"FAIL: capture already exists: {out}")
    for folder in ("cfg", "nvram", "states", "home", "snapshots"):
        (out / folder).mkdir(parents=True)
    env = clean_reference_environment()
    env.update(MSLUG_SOUND_DIR=out.as_posix(), MSLUG_SOUND_EVENTS=events, MSLUG_SOUND_FRAMES=str(frames),
               MSLUG_SOUND_COMMANDS=",".join(f"{frame}:{code:x}" for frame, code in (commands or {}).items()))
    if edges:
        env["MSLUG_SOUND_EDGES"] = "1"
    if pokes is not None:
        env["MSLUG_SOUND_POKES"] = str(pokes)
    if registers:
        env["MSLUG_SOUND_REGISTERS"] = ",".join(f"{frame}:{pair}:{reg:x}:{value:x}" for frame, writes in registers.items()
                                                for pair, reg, value in writes)
    command = [str(mame), "mslug2", "-noreadconfig", "-rompath", str(rompath), "-nonvram_save", "-noautosave",
               "-sound", "none", "-samplerate", "55556", "-wavwrite", str(out / "out.wav"), "-video", "none", "-nothrottle",
               "-skip_gameinfo", "-autoboot_delay", "0", "-autoboot_script", str(ROOT / "tools/reference_sound.lua"),
               "-seconds_to_run", str(frames // 59 + 30)]
    for option, folder in (("cfg_directory", "cfg"), ("nvram_directory", "nvram"), ("state_directory", "states"),
                           ("homepath", "home"), ("snapshot_directory", "snapshots")):
        command += ["-" + option, str(out / folder)]
    with (out / "mame.log").open("w", encoding="utf-8") as log:
        subprocess.run(command, cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=1800)
    if "SOUND_CAPTURE_DONE" not in (out / "mame.log").read_text(encoding="utf-8", errors="replace"):
        raise SystemExit(f"FAIL: the capture did not finish; see {out / 'mame.log'}")
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name")
    parser.add_argument("--frames", type=int, default=3600)
    parser.add_argument("--events", default="", help="comma-separated <frame>:<button>:<length>")
    parser.add_argument("--sweep", choices=("songs", "effects", "chip"),
                        help="also play every song or effect in the ROM, or test the chip's square waves without the driver")
    parser.add_argument("--length", type=int, default=1200, help="frames for each song of a sweep")
    parser.add_argument("--part", type=int, nargs=2, default=(0, 1), metavar=("K", "N"), help="only the songs K, K+N, ... of the sweep")
    parser.add_argument("--session", type=Path, metavar="FILE",
                        help="send the commands that `sound_probe session` listed for a native run, with --from and --to in periods")
    parser.add_argument("--from", dest="first", type=int, default=0)
    parser.add_argument("--to", dest="last", type=int, default=1 << 30)
    parser.add_argument("--pokes", type=int, metavar="SEED",
                        help="write random values into the driver's voices and tracks, for the branches that no song in the ROM takes")
    parser.add_argument("--edges", action="store_true", help="note which branches the driver took, for tools/rom_graph.py --sound")
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    args = parser.parse_args()
    commands, registers = {}, None
    if args.sweep == "chip":
        commands, registers, args.frames = chip_test()
    elif args.sweep:
        commands, args.frames = sweep(args.sweep, args.length, *args.part)
    elif args.session:
        for kind, period, value in (line.split()[:3] for line in args.session.read_text().splitlines() if line.startswith("COMMAND")):
            if args.first <= int(period) < args.last:
                commands[FIRST + int(period) - args.first] = int(value, 16)
        args.frames = max(commands) + 120
    print(capture(args.name, args.frames, args.events, commands, registers, args.mame, args.rompath, args.edges, args.pokes))


if __name__ == "__main__":
    main()
