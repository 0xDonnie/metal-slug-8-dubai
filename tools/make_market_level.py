#!/usr/bin/env python3
"""Build the level "Market assault" as a mod, out of your own ROM set.

  python tools/make_market_level.py            writes mods/market-assault/mod.txt
  python tools/make_market_level.py --preview  also draws the map to build/level_tool/market-assault.png

The mod replaces Mission 1 while it is switched on. The map is new: columns of the original one in another order, with
walkways between the roofs. The event script is new too. The generated mod.txt holds numbers copied from the ROM: keep it
to yourself.
"""
import argparse
import struct

from level_tool import Levels, palettes_of
from mod_tool import MODS, ROOT, write_png

RECORD, MAP = 0x08ED7C, 0x0531AE            # the only area of Mission 1, its main map
CELLS, TERRAIN, EVENTS = 0x2C2D00, 0x2C7100, 0x0EE7D0
EVENTS_END = 0x0F0000
# For columns from here on: the first row that the camera's main layer shows, and how many. Up to column 0x4F the original hides
# rows of its empty sky, so these records have to move with the columns. Records from column 0x50 on stay.
ROWS_SHOWN, FULL_FROM = 0x053202, 0x50
FOOTPRINTS = 0x0531F6       # the map of the trodden sand, which the game copies cell by cell under a player's feet
COLUMNS, ROWS = 240, 18
ROOF_ROW, ROOF_TILES, ROOF_SHAPE = 6, (86, 87, 88, 89), 0x3B3B0000

# First and last column of the original. Columns 98 to 141 and 200 to 239 stay where they were: the collapsing house and the
# last fight draw there by themselves.
PIECES = [(36, 79), (80, 97), (98, 115), (80, 97), (98, 141), (176, 199), (142, 157), (158, 175), (200, 239)]
WALKWAYS = [(55, 61), (73, 79), (91, 97)]    # new columns, between the roofs


def build_map(rom):
    cells, terrain, columns, rows = rom.descriptor(MAP)
    assert (columns, rows) == (COLUMNS, ROWS)
    order = [column for first, last in PIECES for column in range(first, last + 1)]
    assert len(order) == COLUMNS and order[98:142] == list(range(98, 142)) and order[200:] == list(range(200, 240))
    picture = [[rom.l(cells + (c * ROWS + r) * 4) for r in range(ROWS)] for c in order]
    ground = [[rom.l(terrain + (c * ROWS + r) * 4) for r in range(ROWS)] for c in order]
    for first, last in WALKWAYS:
        for column in range(first, last + 1):
            source = ROOF_TILES[column % len(ROOF_TILES)]
            picture[column][ROOF_ROW] = rom.l(cells + (source * ROWS + ROOF_ROW) * 4)
            ground[column][ROOF_ROW] = ROOF_SHAPE
    return picture, ground


def build_rows_shown(rom):
    """The records before column FULL_FROM as (address, old, new) longs: column in the high word, rows in the low one."""
    old, at = [], ROWS_SHOWN
    while rom.w(at) < FULL_FROM:
        old.append((rom.w(at), rom.w(at + 2)))
        at += 4
    full = rom.w(at + 2)
    assert rom.w(at) == FULL_FROM and full == ROWS
    first, last = PIECES[0]
    assert last == FULL_FROM - 1 and all(start >= FULL_FROM for start, _ in PIECES[1:])
    before = [rows for start, rows in old if start <= first][-1]
    new = [(0, before)] + [(start - first, rows) for start, rows in old if start > first] + [(last - first + 1, full)]
    while len(new) < len(old):
        new.append((new[-1][0] + 1, full))
    assert len(new) == len(old) and new[-1][0] < FULL_FROM
    return [(ROWS_SHOWN + 4 * i, a << 16 | b, c << 16 | d) for i, ((a, b), (c, d)) in enumerate(zip(old, new))]


def move_footprints(rom):
    """The trodden sand begins as many columns further on as the main map does: (address, old, new) longs of its descriptor."""
    cells, terrain, columns, rows = rom.descriptor(FOOTPRINTS)
    skipped = PIECES[0][0]
    assert terrain == 0 and skipped < columns
    return [(FOOTPRINTS, cells, cells + skipped * rows * 4),
            (FOOTPRINTS + 8, columns << 16 | rows, (columns - skipped) << 16 | rows)]


class Events:
    """The commands of an event script, see "Mission event scripts" in docs/reconstruction.md."""
    def __init__(self, rom):
        self.rom, self.out, self.last = rom, bytearray(), 0

    def raw(self, command, *words):
        self.out += struct.pack(f">BB{len(words)}H", command, 2 + 2 * len(words), *(w & 0xFFFF for w in words))

    def at(self, progress):
        assert progress >= self.last, hex(progress)
        self.last = progress
        self.raw(0, progress, 0xFFFF)

    def copy(self, first, last, shift=0):
        """Commands of the original from address first up to last; shift moves waits and places on the map, in pixels."""
        at = first
        while at < last:
            command, size = self.rom.b(at), self.rom.b(at + 1)
            words = [self.rom.w(at + i) for i in range(2, size, 2)]
            if shift:
                if command == 0:
                    words[0] += shift
                    if words[1] != 0xFFFF:
                        words[1] += shift
                elif command in (8, 17):
                    words[2] += shift
                elif command == 7 and not words[0] & 8:
                    words[2] += shift
            self.raw(command, *words)
            at += size
        assert at == last

    # Enemies come in from the right edge (0x160) unless said otherwise. The arguments are those of the original's spawns.
    def soldier(self, y=0x40, kind=0x00C8):
        self.raw(7, 0x000A, kind, 0x0160, y, 1, 0, 0, 0, 0xB4)

    def on_roof(self, y=0xC0):
        self.raw(7, 0x0009, 0x00C8, 0x0150, y, 1, 1)

    def prisoner(self, y, item):
        self.raw(7, 0x0908, 0x0394, 0x0160, y, 0, 0, 0, item, 0x0708)

    def wave(self, every, until, count, together=2, y=0x40):
        self.raw(8, 0, every, until, count, 0x0A00)
        self.raw(11, 0x0002, together)
        self.soldier(y)


def build_events(rom):
    e = Events(rom)
    # The palm gate.
    e.at(0x18); e.soldier(); e.prisoner(0x40, 0x06)
    e.at(0x50); e.wave(0x1E, 0xE0, 3)
    e.at(0xE8); e.copy(0x0E0808, 0x0E08FC)                                   # the hidden prisoners' row, as in the first market
    # First house: from the roof and from the ledge.
    e.at(0x180); e.on_roof(0xC0); e.on_roof(0x90)
    e.at(0x1D0); e.prisoner(0xC0, 0x35)
    e.at(0x210); e.wave(0x14, 0x2C0, 5)
    # Second house.
    e.at(0x2A0); e.on_roof(0xC0); e.on_roof(0xC0); e.on_roof(0x90)
    e.at(0x300); e.soldier(kind=0x00C0); e.soldier()
    # The camera stops for the first fight and then goes on, exactly as in the original.
    e.copy(0x0E0928, 0x0E0978)
    e.last = 0x368
    # Third house, with the walkway full.
    e.at(0x3B8); e.raw(7, 0x0908, 0x039C, 0x0160, 0x92, 0, 0, 0, 0x29, 0x0384)
    e.at(0x3F0); e.on_roof(0xC0); e.on_roof(0x90)
    e.at(0x430); e.wave(0x14, 0x4C0, 4)
    e.at(0x4A0); e.on_roof(0xC0); e.on_roof(0xC0)
    e.at(0x4F8); e.on_roof(0x90); e.soldier()
    # Second fight, the scaffold and the collapsing house.
    e.copy(0x0E0A60, 0x0E0D14)
    e.last = 0x780
    # The factory now comes first.
    e.copy(0x0E0D14, 0x0E0D2A)
    e.at(0x810); e.copy(0x0E0ED0, 0x0E0F24, -0x220)
    e.at(0x850); e.wave(0x1E, 0x900, 4, y=0xA0)
    e.at(0x8C0); e.prisoner(0xA0, 0x06)
    e.at(0x920); e.wave(0x14, 0x9C0, 5)
    # Then the warehouse, and the tower behind the wall 0x180 pixels further on.
    e.copy(0x0E0D4A, 0x0E0E40, 0x180)
    e.last = 0xAA8
    e.at(0xB00); e.wave(0x1E, 0xBC0, 5)
    e.at(0xB38); e.prisoner(0xA0, 0x06)
    e.at(0xB70); e.copy(0x0E0F9A, 0x0E0FAE)
    e.at(0xBD0); e.wave(0x1E, 0xC40, 4)
    # The last fights as in the original.
    end = 0x0E1122
    e.copy(0x0E0FF2, end)
    e.out += bytes(rom.b(end + i) for i in range(2))
    assert EVENTS + len(e.out) <= EVENTS_END
    return bytes(e.out) + bytes(len(e.out) % 2)


def numbers(address, data, was_zero=True):
    for at in range(0, len(data), 64):
        part = struct.unpack(f">{len(data[at:at + 64]) // 2}H", data[at:at + 64])
        was = " was " + ", ".join("0" for _ in part) if was_zero else ""
        yield f"word 0x{address + at:06X}{was} = " + ", ".join(f"0x{w:X}" for w in part)


def pack(table):
    return struct.pack(f">{COLUMNS * ROWS}I", *(value for column in table for value in column))


def draw(rom, picture, ground, out):
    palettes, width = palettes_of(rom, RECORD), COLUMNS * 16
    pixels = bytearray(b"\x70\xA0\xD0" * (width * ROWS * 16))
    for c, column in enumerate(picture):
        for r, value in enumerate(column):
            slot, attribute = value >> 8 & 0xFF, value & 0xFF
            colours = palettes.get(slot) or [(i * 17,) * 3 for i in range(16)]
            for y, line in enumerate(rom.tile((attribute & 0x30) << 12 | value >> 16, attribute & 3)):
                for x, v in enumerate(line):
                    if v:
                        at = ((r * 16 + y) * width + c * 16 + x) * 3
                        pixels[at:at + 3] = bytes(colours[v])
    write_png(out, width, ROWS * 16, pixels)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--preview", action="store_true")
    args = parser.parse_args()
    rom = Levels()
    picture, ground = build_map(rom)
    events = build_events(rom)
    pointer = 0xE0000 + rom.w(RECORD + 0x10)
    lines = ["name = Market assault", "author = 0xDonnie", "version = 1",
             "about = A new first mission: a longer market street with walkways between the roofs.", "",
             "# Made by tools/make_market_level.py. Contains numbers from the ROM set: do not pass this file on.",
             f"long 0x{MAP:06X} was 0x{rom.l(MAP):X}, 0x{rom.l(MAP + 4):X} = 0x{CELLS:X}, 0x{TERRAIN:X}",
             f"long 0x{pointer:06X} was 0x{rom.l(pointer):X} = 0x{EVENTS:X}"]
    lines += [f"long 0x{at:06X} was 0x{old:X} = 0x{new:X}"
              for at, old, new in build_rows_shown(rom) + move_footprints(rom)]
    lines += [*numbers(CELLS, pack(picture)), *numbers(TERRAIN, pack(ground)), *numbers(EVENTS, events)]
    folder = MODS / "market-assault"
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "mod.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"{folder / 'mod.txt'}: {COLUMNS} columns, {len(events)} bytes of events")
    if args.preview:
        out = ROOT / "build/level_tool/market-assault.png"
        draw(rom, picture, ground, out)
        print(out)


if __name__ == "__main__":
    main()
