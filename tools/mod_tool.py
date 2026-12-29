#!/usr/bin/env python3
"""Make mods for the native game. docs/modding.md explains the files.

  python tools/mod_tool.py new red-tank                       start a mod: mods/red-tank/mod.txt
  python tools/mod_tool.py check red-tank [more...]           load it like the game does and show its mistakes
  python tools/mod_tool.py look [--capture REPORT] [--period N] [--script TEXT] [--out DIR]
        everything on the screen of a moment as pictures to paint over, with the lines for mod.txt. The moment is the
        newest F6 capture of the game, or one of a script (docs/modding.md).
  python tools/mod_tool.py sprite ADDRESS --palette N         one sprite as a picture
  python tools/mod_tool.py tiles FIRST COUNT --palette N      tiles of the sprite ROM, 16 in a row
  python tools/mod_tool.py fix FIRST COUNT --palette N        tiles of the text layer, 32 in a row; letters are at 0x300 + ASCII
  python tools/mod_tool.py palette N [N...]                   colours of palettes, as lines for mod.txt
  python tools/mod_tool.py text WORDS                         where the ROM holds a text
  python tools/mod_tool.py names                              the names that rules know

Pictures come from your own ROM set: keep them to yourself. Git ignores *.png and *.wav.
"""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import zlib

ROOT = Path(__file__).resolve().parents[1]
ROMS = ROOT / "ROM/extracted"
MODS = Path(os.environ.get("MSLUG_MODS", ROOT / "mods"))
PROBE = ROOT / "build/Release" / ("display_probe.exe" if os.name == "nt" else "display_probe")
MAGENTA = (255, 0, 255)
SPRITE_END, PALETTES, PALETTE_COUNT = 0x9D0DE, 0x100000, 0x600
SCREEN = (320, 224)
TEMPLATE = """name = {name}
author =
version = 1
about = What it changes, in a sentence.

# Lines beginning with # are comments. docs/modding.md shows everything that can stand here, for example:
#   word 0x092468 was 30 = 60
#   palette 0x376 colour 12 = #3050C0
#   sprite 0x1234A6 palette 0x376 = "picture.png"
#   sound 0x112D = "machine_gun.wav"
#   frame: p1_grenades = max(p1_grenades, 10)
"""


def number(text):
    return int(text, 0)


class Rom:
    def __init__(self, directory=ROMS):
        def load(name):
            return (directory / name).read_bytes()
        self.p1, self.p2, self.fix = load("241-p1.be.bin"), load("241-p2.be.bin"), load("241-s1.s1")
        self.c = [load(f"241-c{n}.c{n}") for n in (1, 2, 3, 4)]
        self.records = []

    def word(self, at):
        return self.p2[at] << 8 | self.p2[at + 1]

    def signed(self, at):
        value = self.word(at)
        return value - 0x10000 if value & 0x8000 else value

    def palette(self, which):
        """16 RGB colours; the first is the transparent one."""
        words = [self.word(PALETTES + 32 * which + 2 * i) for i in range(16)]
        channels = [[value >> shift & 31 for shift in (10, 5, 0)] for value in words]
        return [MAGENTA] + [tuple(v << 3 | v >> 2 for v in rgb) for rgb in channels[1:]]

    def tile(self, code, attribute=0):
        """16 rows of 16 colour numbers."""
        pair, at = (code >> 17 & 1) * 2, (code & 0x1FFFF) * 64
        rows = []
        for y in range(16):
            row = []
            for half in (32, 0):
                planes = [self.c[pair + plane // 2][at + half + y * 2 + plane % 2] for plane in range(4)]
                row += [sum((planes[plane] >> x & 1) << plane for plane in range(4)) for x in range(8)]
            rows.append(row[::-1] if attribute & 1 else row)
        return rows[::-1] if attribute & 2 else rows

    def fix_tile(self, code):
        data = self.fix[code * 32:code * 32 + 32]
        return [[data[(16, 24, 0, 8)[x // 2] + y] >> (x % 2 * 4) & 15 for x in range(8)] for y in range(8)]

    def sprite(self, address):
        """(width, height, colour numbers row by row)"""
        at = address - 0x100000
        if at not in self.sprites():
            raise SystemExit(f"no sprite begins at 0x{address:06X}")
        count, attribute = self.p2[at], self.p2[at + 1]
        at += 2
        blocks = []
        for _ in range(count):
            columns, rows = self.p2[at + 4], self.p2[at + 5]
            blocks.append((self.signed(at), -self.signed(at + 2), columns, rows, at + 6))
            at += 6 + 2 * columns * rows
        if not blocks:
            return 0, 0, []
        west, north = min(b[0] for b in blocks), min(b[1] for b in blocks)
        width = max(b[0] + b[2] * 16 for b in blocks) - west
        height = max(b[1] + b[3] * 16 for b in blocks) - north
        pixels = [0] * (width * height)
        for x, y, columns, rows, codes in blocks:
            for index in range(columns * rows):
                tile = self.tile((attribute & 0x30) << 12 | self.word(codes + 2 * index), attribute)
                left, top = x - west + index // rows * 16, y - north + index % rows * 16
                for line in range(16):
                    for column in range(16):
                        if tile[line][column]:
                            pixels[(top + line) * width + left + column] = tile[line][column]
        return width, height, pixels

    def sprites(self):
        """Where the sprite records begin in P2, in order; what they cover is self.spans."""
        if not self.records:
            at = 0
            while at < SPRITE_END:
                self.records.append(at)
                count = self.p2[at]
                at += 2
                for _ in range(count):
                    at += 6 + 2 * self.p2[at + 4] * self.p2[at + 5]
            self.known = set(self.records)
        return self.known

    def sprite_at(self, position):
        """The record that this place in P2 belongs to."""
        self.sprites()
        low, high = 0, len(self.records)
        while high - low > 1:
            middle = (low + high) // 2
            low, high = (middle, high) if self.records[middle] <= position else (low, middle)
        return self.records[low]


def write_png(path, width, height, pixels, palette=None):
    """Colour numbers with their palette, colour 0 transparent, or packed RGB bytes without one."""
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    size = 1 if palette else 3
    body = bytes(pixels)
    rows = b"".join(b"\0" + body[y * width * size:(y + 1) * width * size] for y in range(height))
    data = b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 3 if palette else 2, 0, 0, 0))
    if palette:
        data += chunk(b"PLTE", bytes(channel for rgb in palette for channel in rgb)) + chunk(b"tRNS", b"\0")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data + chunk(b"IDAT", zlib.compress(rows, 9)) + chunk(b"IEND", b""))


def sheet(tiles, across, size):
    """Tiles side by side as (width, height, colour numbers)."""
    down = (len(tiles) + across - 1) // across
    width = across * size
    pixels = [0] * (width * down * size)
    for index, tile in enumerate(tiles):
        for y, row in enumerate(tile):
            start = (index // across * size + y) * width + index % across * size
            pixels[start:start + size] = row
    return width, down * size, pixels


def ranges(numbers):
    """0x10-0x1F 0x30"""
    out = []
    for value in numbers:
        if out and out[-1][1] + 1 == value:
            out[-1][1] = value
        else:
            out.append([value, value])
    # A single number would stand for as many tiles as the picture has.
    return " ".join(f"0x{a:X}" if a == b and len(out) > 1 else f"0x{a:X}-0x{b:X}" for a, b in out)


def run_probe(*arguments):
    if not PROBE.exists():
        raise SystemExit(f"{PROBE} is missing; build it with: python tools/dev.py build")
    return subprocess.run([str(PROBE), *map(str, arguments)], capture_output=True, text=True,
                          env={**os.environ, "MSLUG_MODS": str(MODS)})


def replay(script, period, start="boot", options=(), folder=ROOT / "build/mod_tool"):
    """The picture, work RAM and VRAM of native play at that period."""
    folder.mkdir(parents=True, exist_ok=True)
    script_file, files = folder / "script.txt", [folder / name for name in ("picture.rgb", "ram.bin", "vram.bin")]
    script_file.write_text(script or "-")
    result = run_probe(*options, "play", ROMS, start, period, f"@{script_file}", *files)
    if result.returncode:
        raise SystemExit(result.stderr.strip() or "the replay failed")
    if " STOP " in result.stdout:
        print(result.stdout.strip(), file=sys.stderr)
    return [file.read_bytes() for file in files]


def newest_capture():
    reports = list((ROOT / "build").glob("native_*_report.txt"))
    if not reports:
        raise SystemExit("there is no capture yet: press F6 in the game, or name a moment with --script and --period")
    return max(reports, key=lambda path: path.stat().st_mtime)


def on_screen(rom, ram, vram):
    """[(sprite address, palette)], {palette: [background tiles]} and {palette: [text tiles]} of what the game shows."""
    def long(at):
        return int.from_bytes(ram[at:at + 4], "big")

    def slot_palettes(slot):
        """Its palette, and while the slot fades the one it began with or ends with."""
        ends = [long(0x921A + 16 * slot + offset) - 0x200000 for offset in (2, 6)]
        return [at // 32 for at in ends if 0 <= at < 32 * PALETTE_COUNT and at % 32 == 0]
    sprites, tiles, sprite_tiles = {}, {}, set()
    for buffer in (0x6658, 0x7C2E):
        end = int.from_bytes(ram[buffer + 0x11D0:buffer + 0x11D2], "big")
        for at in range(buffer, buffer + min(end, 0x11D0) // 12 * 12, 12):
            pointer = long(at + 8) - 0x200000
            for palette in slot_palettes(ram[at]) if 0 <= pointer < SPRITE_END else []:
                sprites.setdefault((rom.sprite_at(pointer) + 0x100000, palette))
    for address, _ in sprites:
        at, count = address - 0x100000 + 2, rom.p2[address - 0x100000]
        attribute = rom.p2[address - 0x100000 + 1]
        for _ in range(count):
            size = rom.p2[at + 4] * rom.p2[at + 5]
            sprite_tiles |= {(attribute & 0x30) << 12 | rom.word(at + 6 + 2 * i) for i in range(size)}
            at += 6 + 2 * size
    words = struct.unpack(f">{len(vram) // 2}H", vram)
    for strip in range(1, 381):
        height = words[0x8200 + strip] & 0x3F
        for row in range(min(height, 32)):
            code, attribute = words[strip * 64 + row * 2], words[strip * 64 + row * 2 + 1]
            code |= (attribute & 0xF0) << 12
            for palette in slot_palettes(attribute >> 8) if code and code < 0x40000 and code not in sprite_tiles else []:
                # Water and the like: the hardware shows 4 or 8 tiles in turn.
                frames = 8 if attribute & 8 else 4 if attribute & 4 else 1
                tiles.setdefault(palette, {}).update(dict.fromkeys(range(code // frames * frames, code // frames * frames + frames)))
    letters = {}
    for word in words[0x7000:0x7500]:
        if any(rom.fix[(word & 0xFFF) * 32:(word & 0xFFF) * 32 + 32]):
            for palette in slot_palettes(word >> 12):
                letters.setdefault(palette, set()).add(word & 0xFFF)
    return list(sprites), *({palette: sorted(codes) for palette, codes in found.items()} for found in (tiles, letters))


def look(rom, args):
    script, period, start, pacing = args.script, args.period, args.start, []
    if script is None:
        report = Path(args.capture) if args.capture else newest_capture()
        text = report.read_text(encoding="utf-8", errors="replace")
        script = report.with_name(report.name.replace("_report", "_inputs")).read_text().strip()
        fields = dict(line.split(": ", 1) for line in text.splitlines() if ": " in line)
        start = next((word for word in ("machine", "attract", "boot") if word in fields.get("Origin", "")), start)
        period = period or int(fields["Display periods"])
        pacing = ["--original-pacing"] * (fields.get("Pacing") == "original")
        print(f"{report.name}, period {period}")
    if period is None:
        raise SystemExit("--script needs --period")
    picture, ram, vram = replay(script, period, start, pacing)
    out = Path(args.out) if args.out else ROOT / "build/mod_tool/look"
    out.mkdir(parents=True, exist_ok=True)
    write_png(out / "screen.png", *SCREEN, picture)
    sprites, tiles, letters = on_screen(rom, ram, vram)
    lines = []
    for address, palette in sorted(sprites):
        width, height, pixels = rom.sprite(address)
        if not width:
            continue
        name = f"sprite_{address:06X}_{palette:03X}.png"
        write_png(out / name, width, height, pixels, rom.palette(palette))
        lines.append(f'sprite 0x{address:06X} palette 0x{palette:X} = "{name}"')
    for palette, codes in sorted(tiles.items()):
        name = f"tiles_{codes[0]:05X}_{palette:03X}.png"
        write_png(out / name, *sheet([rom.tile(code) for code in codes], 16, 16), rom.palette(palette))
        lines.append(f'tiles {ranges(codes)} palette 0x{palette:X} = "{name}"')
    for palette, codes in sorted(letters.items()):
        name = f"fix_{codes[0]:03X}_{palette:03X}.png"
        write_png(out / name, *sheet([rom.fix_tile(code) for code in codes], 32, 8), rom.palette(palette))
        lines.append(f'fix {ranges(codes)} palette 0x{palette:X} = "{name}"')
    (out / "lines.txt").write_text("# Copy the pictures that you paint over into your mod's folder, and their lines into its mod.txt.\n"
                                   + "\n".join(lines) + "\n")
    print(f"{len(sprites)} sprites, {sum(map(len, tiles.values()))} background tiles and {sum(map(len, letters.values()))} letters are in {out}\n"
          f"screen.png shows the moment, lines.txt has the lines for mod.txt.")


def find_text(rom, words):
    found = 0
    for data, base in ((rom.p1, 0), (rom.p2, 0x100000)):
        for match in re.finditer(rb"[\x20-\x7E]*" + re.escape(words.encode()) + rb"[\x20-\x7E]*", data, re.IGNORECASE):
            # `\p` and `\c` commands with their number stand before many texts.
            address, text = base + match.start(), match[0].decode()
            if '"' not in text and "\\" not in text:
                print(f'text 0x{address:06X} was "{text}" = "{text}"')
                found += 1
    if not found:
        raise SystemExit("the ROM has no such text. Some letters are pictures: see the command look")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("new").add_argument("name")
    commands.add_parser("check").add_argument("names", nargs="+")
    show = commands.add_parser("look")
    show.add_argument("--capture", help="the .txt report of an F6 capture; default the newest")
    show.add_argument("--period", type=int)
    show.add_argument("--script", help="an input script, or @FILE, instead of a capture")
    show.add_argument("--start", default="boot")
    show.add_argument("--out")
    one = commands.add_parser("sprite")
    one.add_argument("address", type=number)
    for name in ("tiles", "fix"):
        some = commands.add_parser(name)
        some.add_argument("first", type=number)
        some.add_argument("count", type=number)
        some.add_argument("--palette", type=number, required=True)
        some.add_argument("--out")
    one.add_argument("--palette", type=number, required=True)
    one.add_argument("--out")
    commands.add_parser("palette").add_argument("numbers", type=number, nargs="+")
    commands.add_parser("text").add_argument("words")
    commands.add_parser("names")
    args = parser.parse_args()

    if args.command == "new":
        if not re.fullmatch(r"[A-Za-z0-9_-]+", args.name):
            raise SystemExit("a mod's folder is named with letters, digits, - and _")
        file = MODS / args.name / "mod.txt"
        if file.exists():
            raise SystemExit(f"{file} is there already")
        file.parent.mkdir(parents=True, exist_ok=True)
        file.write_text(TEMPLATE.format(name=args.name.replace("-", " ").replace("_", " ").capitalize()))
        return print(f"wrote {file}\nF4 in the game switches it on.")
    if args.command in ("check", "names"):
        result = run_probe("mods", ROMS, MODS, "+".join(args.names)) if args.command == "check" else run_probe("mods", ROMS, MODS)
        print((result.stdout + result.stderr).strip())
        raise SystemExit(result.returncode)

    rom = Rom()
    if args.command == "look":
        return look(rom, args)
    if args.command == "text":
        return find_text(rom, args.words)
    if args.command == "palette":
        for which in args.numbers:
            print(f"palette 0x{which:X} = " + ", ".join("#%02X%02X%02X" % rgb for rgb in rom.palette(which)[1:]))
        return None
    out = Path(args.out) if args.out else ROOT / "build/mod_tool"
    if args.command == "sprite":
        size, name = rom.sprite(args.address), f"sprite_{args.address:06X}_{args.palette:03X}.png"
        line = f"sprite 0x{args.address:06X}"
    else:
        codes = range(args.first, args.first + args.count)
        size = sheet([rom.tile(code) for code in codes], 16, 16) if args.command == "tiles" else sheet([rom.fix_tile(code) for code in codes], 32, 8)
        name = f"{args.command}_{args.first:05X}_{args.palette:03X}.png"
        line = f"{args.command} {ranges(codes)}"
    write_png(out / name, *size, rom.palette(args.palette))
    return print(f'{out / name}\n{line} palette 0x{args.palette:X} = "{name}"')


if __name__ == "__main__":
    main()
