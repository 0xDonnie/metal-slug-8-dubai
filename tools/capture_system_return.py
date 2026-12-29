#!/usr/bin/env python3
"""Record how the MVS system ROM answers when the cartridge returns to it (0xC00444), silently in MAME.

Plays the cartridge from power-on with scripted coins and buttons until it has returned to the system ROM --returns
times and runs on for --after frames. The start states, frame trace, calls and pictures go to a disposable directory
build/system_return/<name>/ (tools/reference_system_return.lua describes them). Nothing captured here may be committed.

  python tools/capture_system_return.py nocredit --events 1200:coin1:6,2580:start1:6
  python tools/capture_system_return.py coin_later --events 1200:coin1:6,2580:start1:6,r+400:coin1:6
"""
import argparse
from pathlib import Path
import subprocess

from audit_recomp import ROOT
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS, check_roms
from reference_environment import clean_reference_environment

OUTPUT = ROOT / "build/system_return"
CARD_BYTES = 2048


def formatted_card():
    """What the system ROM's format leaves (src/runtime/memory_card.cpp describes the layout)."""
    card = bytearray(byte for at in range(0, CARD_BYTES, 2) for byte in (2 * at >> 8, 2 * at & 0xFF))
    card[:0x10] = bytes([0] * 10 + [0x10, 0, 0, 10, 10, 0])
    card[0x10:0x20] = b" " * 16
    card[0x20:0x30:2] = b"NEO-GEO\x80"
    card[0x30] = 2
    card[0x40:0xC0:4] = b"\xFF" * 32
    card[0xC0:0x140] = (bytes([2] * 5) + bytes(59)) * 2
    return bytes(card)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name")
    parser.add_argument("--events", default="1200:coin1:6,2580:start1:6",
                        help="comma-separated <frame or r[n]+frames>:<button>:<length>")
    parser.add_argument("--pokes", default="", help="comma-separated <frame>:<address>:<byte> work RAM writes, hexadecimal")
    parser.add_argument("--load", type=Path, help="start state that replaces the game's own at the first of --wait-frames")
    parser.add_argument("--returns", type=int, default=1)
    parser.add_argument("--after", type=int, default=600)
    parser.add_argument("--stop", type=int, default=20000, help="give up at this frame")
    parser.add_argument("--pixels", type=int, default=0, help="save the pictures of this many frames after each return")
    parser.add_argument("--pixel-step", type=int, default=1)
    parser.add_argument("--pixel-frames", default="", help="also save the pictures of frames FIRST-LAST")
    parser.add_argument("--display-frames", default="", help="save the complete state at the end of frames FIRST-LAST")
    parser.add_argument("--wait-frames", default="", help="also save the root waits of frames FIRST-LAST")
    parser.add_argument("--waits", type=int, default=4, help="root wait states to save after each entry")
    parser.add_argument("--used-machine", action="store_true", help="let MAME set up its backup RAM first. Without this, the "
                        "recording begins after the restart that ends a machine's very first start, with that start's VRAM")
    parser.add_argument("--scores", help="with --used-machine: the 120 bytes 0x10F000..0x10F077, hexadecimal, that an earlier game "
                        "left in the backup RAM (0xD00320)")
    parser.add_argument("--card", help="a memory card in the slot: \"new\" (never formatted), \"empty\" (formatted) or a 2 KB file, "
                        "of which the recording uses a copy")
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    args = parser.parse_args()
    check_roms(args.rompath)
    out = OUTPUT / args.name
    if out.exists():
        raise SystemExit(f"FAIL: capture already exists: {out}")
    for name in ("cfg", "nvram", "states", "home", "snapshots"):
        (out / name).mkdir(parents=True)
    env = clean_reference_environment()
    env.update(MSLUG_RETURN_DIR=out.as_posix(), MSLUG_RETURN_EVENTS=args.events, MSLUG_RETURN_POKES=args.pokes,
               MSLUG_RETURN_LOAD=args.load.resolve().as_posix() if args.load else "",
               MSLUG_RETURN_COUNT=str(args.returns),
               MSLUG_RETURN_AFTER=str(args.after), MSLUG_RETURN_STOP=str(args.stop), MSLUG_RETURN_PIXELS=str(args.pixels),
               MSLUG_RETURN_PIXEL_STEP=str(args.pixel_step), MSLUG_RETURN_PIXEL_FRAMES=args.pixel_frames,
               MSLUG_RETURN_DISPLAY_FRAMES=args.display_frames, MSLUG_RETURN_WAIT_FRAMES=args.wait_frames, MSLUG_RETURN_BOUNDARIES=str(args.waits))
    if args.card:
        image = {"new": bytes(CARD_BYTES), "empty": formatted_card()}.get(args.card) or Path(args.card).read_bytes()
        if len(image) != CARD_BYTES:
            raise SystemExit(f"FAIL: a memory card has {CARD_BYTES} bytes")
        (out / "card.neo").write_bytes(image)
        env["MSLUG_RETURN_CARD"] = "1"
    command = [str(args.mame), "mslug2", "-noreadconfig", "-rompath", str(args.rompath), "-nonvram_save", "-noautosave",
               "-sound", "none", "-video", "none", "-nothrottle", "-skip_gameinfo", "-autoboot_delay", "0",
               "-autoboot_script", str(ROOT / "tools/reference_system_return.lua"),
               "-seconds_to_run", str(args.stop // 59 + 30)]
    for option, folder in (("cfg_directory", "cfg"), ("nvram_directory", "nvram"), ("state_directory", "states"),
                           ("homepath", "home"), ("snapshot_directory", "snapshots")):
        command += ["-" + option, str(out / folder)]
    if args.card:
        command += ["-memcard", str(out / "card.neo")]
    if args.used_machine:
        script = command.index("-autoboot_script")
        first_start = command[:script] + command[script + 2:]
        first_start.remove("-nonvram_save")
        first_start[first_start.index("-seconds_to_run") + 1] = "16"
        subprocess.run(first_start, cwd=out, env=env, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
                       stderr=subprocess.DEVNULL, check=True, timeout=300)
        if not list((out / "nvram").rglob("saveram")):
            raise SystemExit("FAIL: MAME wrote no backup RAM")
        if args.scores:
            block = bytearray.fromhex(args.scores)
            if len(block) != 120:
                raise SystemExit("FAIL: --scores takes 120 bytes")
            block[0::2], block[1::2] = block[1::2], block[0::2]     # MAME stores words with the low byte first
            for path in (out / "nvram").rglob("saveram"):
                data = bytearray(path.read_bytes())
                data[0x320:0x320 + len(block)] = block
                path.write_bytes(data)
    with (out / "mame.log").open("w", encoding="utf-8") as log:
        subprocess.run(command, cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=900)
    text = (out / "mame.log").read_text(encoding="utf-8", errors="replace")
    if "RETURN_CAPTURE_DONE" not in text or "RETURN_CAPTURE_ERROR" in text:
        raise SystemExit(f"FAIL: the capture did not finish; see {out / 'mame.log'}")
    print(f"{out}: {len(list(out.glob('*.bin')))} files")


if __name__ == "__main__":
    main()
