#!/usr/bin/env python3
"""Look at the stages of the game: areas, maps, terrain and scripts. Reads your own ROM set, writes under build/.

  python tools/level_tool.py areas                 every area of every mission with its scripts and maps
  python tools/level_tool.py map ADDRESS [--out F]  a map as a picture, with its terrain in a second one
  python tools/level_tool.py events MISSION AREA   the event script of an area
  python tools/level_tool.py camera MISSION AREA   the camera script of an area
  python tools/level_tool.py free                  long runs of 0xFF or 0x00 in the program ROMs
"""
import argparse
from pathlib import Path
import struct

from mod_tool import ROOT, Rom, write_png

STAGES, AREA_BYTES, SPAWNS = 0x8ED3C, 0x16, 0x900D4
CAMERA = {0: "palettes", 4: "path", 8: "position", 0xC: "layer", 0x10: "scale", 0x14: "redraw", 0x18: "enable", 0x1C: "hide",
          0x20: "call", 0x24: "wait", 0x28: "bounds", 0x2C: "centre", 0x30: "animate", 0x34: "region", 0x38: "override",
          0x3C: "auto", 0x40: "stop"}
EVENTS = {0: "WAIT progress", 1: "WAIT frames", 2: "WAIT if", 3: "END", 4: "end-choice", 5: "end-group", 6: "skip", 7: "spawn",
          8: "repeat", 9: "group", 10: "choice", 11: "if", 12: "camera-free", 13: "scroll-on", 14: "scroll-off",
          15: "centre", 16: "lines", 17: "repeat+count"}


class Levels(Rom):
    def b(self, a):
        return self.p1[a] if a < 0x100000 else self.p2[a - 0x100000]

    def w(self, a):
        return self.b(a) << 8 | self.b(a + 1)

    def l(self, a):
        return self.w(a) << 16 | self.w(a + 2)

    def areas(self):
        for mission in range(6):
            at, area = self.l(STAGES + 4 * mission), 0
            while self.l(at) != 0xFFFFFFFF and area < 12:
                yield mission, area, at
                at, area = at + AREA_BYTES, area + 1

    def area(self, mission, area):
        return self.l(STAGES + 4 * mission) + area * AREA_BYTES

    def events_of(self, record):
        return self.l(0xE0000 + self.w(record + 0x10))

    def camera(self, at, limit=300):
        for _ in range(limit):
            command, size = self.w(at), self.w(at + 2)
            yield at, command, size, [self.w(at + i) for i in range(4, size, 2)]
            if command not in CAMERA or size == 0 or size > 0x100:
                return
            at += size

    def maps(self, record):
        found = []
        for at, command, size, _ in self.camera(self.l(record + 4)):
            if command == 0xC and self.l(at + 0xC):
                found.append((self.l(at + 4), self.l(at + 0xC), self.w(at + 8), self.w(at + 0xA)))
        return found

    def descriptor(self, at):
        return self.l(at), self.l(at + 4), self.w(at + 8), self.w(at + 10)


def show_areas(rom, _):
    for mission, area, at in rom.areas():
        print(f"mission {mission + 1} area {area} at 0x{at:06X}: palettes 0x{rom.l(at):06X} camera 0x{rom.l(at + 4):06X} "
              f"group 0x{rom.l(at + 8):06X} checkpoints 0x{rom.l(at + 12):06X} events 0x{rom.events_of(at):06X} tune 0x{rom.w(at + 0x12):X}")
        for layer, record, x, y in rom.maps(at):
            cells, terrain, columns, rows = rom.descriptor(record)
            print(f"    layer 0x{layer:06X} map 0x{record:06X}: cells 0x{cells:06X} terrain 0x{terrain:08X} {columns}x{rows} at {x:X},{y:X}")


def show_camera(rom, args):
    for at, command, _, words in rom.camera(rom.l(rom.area(args.mission - 1, args.area) + 4)):
        print(f"0x{at:06X} {CAMERA.get(command, hex(command)):9} " + " ".join(f"{word:04X}" for word in words))


def show_events(rom, args):
    at = rom.events_of(rom.area(args.mission - 1, args.area))
    for _ in range(args.lines):
        command, size = rom.b(at), rom.b(at + 1)
        text = " ".join(f"{rom.w(at + i):04X}" for i in range(2, size, 2))
        extra = ""
        if command == 7:
            offset = rom.w(at + 4)
            entry = rom.l(SPAWNS + (offset - 0x10000 if offset & 0x8000 else offset))
            x, y = rom.w(at + 6), rom.w(at + 8)
            extra = f"   actor 0x{entry & 0xFFFFFF:06X}{'' if entry >> 31 else ' counted'} at {x - 0x10000 if x & 0x8000 else x},{y - 0x10000 if y & 0x8000 else y}"
        print(f"0x{at:06X} {EVENTS.get(command, hex(command)):14} {text}{extra}")
        if command not in EVENTS or command == 3 or size == 0:
            return
        at += size


def show_free(rom, args):
    for name, data, base in (("P1", rom.p1, 0), ("P2", rom.p2, 0x100000)):
        at = 0
        while at < len(data):
            end = at
            while end < len(data) and data[end] == data[at]:
                end += 1
            if end - at >= args.least and data[at] in (0, 0xFF):
                print(f"{name} 0x{base + at:06X}..0x{base + end - 1:06X} {end - at} bytes of 0x{data[at]:02X}")
            at = end


def picture(rom, record, palettes, out):
    """The map in its own colours, and the terrain below it: every shape number as a shade."""
    cells, terrain, columns, rows = rom.descriptor(record)
    width, height = columns * 16, rows * 16
    pixels, cache = bytearray(b"\x40\x00\x40" * (width * height)), {}
    for column in range(columns):
        for row in range(rows):
            at = cells + (column * rows + row) * 4
            low, slot, attribute = rom.w(at), rom.b(at + 2), rom.b(at + 3)
            key = low, slot, attribute
            if key not in cache:
                colours = palettes.get(slot) or [(i * 17,) * 3 for i in range(16)]
                tile = rom.tile((attribute & 0x30) << 12 | low, attribute & 3)
                cache[key] = [b"".join(bytes(colours[v]) if v else b"\x40\x00\x40" for v in line) for line in tile]
            top = (rows - 1 - row if False else row) * 16
            for y, line in enumerate(cache[key]):
                start = ((top + y) * width + column * 16) * 3
                pixels[start:start + 48] = line
    write_png(out, width, height, pixels)
    if 0x200000 <= terrain < 0x300000:
        shade = bytearray(pixels)
        for column in range(columns):
            for row in range(rows):
                at = terrain + (column * rows + row) * 4
                for i, (dx, dy) in enumerate(((0, 0), (8, 0), (0, 8), (8, 8))):
                    value = rom.b(at + i)
                    if not value & 15:
                        continue
                    colour = ((255, 0, 0), (0, 255, 0), (255, 255, 0), (0, 255, 255))[(value >> 5) & 3]
                    for y in range(8):
                        for x in range((y + value) % 2, 8, 2):
                            start = ((row * 16 + dy + y) * width + column * 16 + dx + x) * 3
                            shade[start:start + 3] = bytes(colour)
        write_png(out.with_name(out.stem + "-terrain.png"), width, height, shade)


def palettes_of(rom, record):
    """Slot number -> colours, from the area's fade list: words slot, palette, delay."""
    found = {}
    for at, command, _, _ in rom.camera(rom.l(record + 4)):
        if command != 0:
            continue
        entry = rom.l(at + 4)
        while rom.w(entry) != 0xFFFF:
            if rom.w(entry + 2) < 0x600:
                found.setdefault(rom.w(entry) & 0xFF, rom.palette(rom.w(entry + 2)))
            entry += 6
    return found


def show_map(rom, args):
    record = args.address
    for _, _, at in rom.areas():
        if any(found[1] == record for found in rom.maps(at)):
            break
    else:
        raise SystemExit(f"no area uses the map 0x{record:06X}")
    out = Path(args.out) if args.out else ROOT / f"build/level_tool/map-{record:06X}.png"
    picture(rom, record, palettes_of(rom, at), out)
    print(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("areas").set_defaults(run=show_areas)
    one = commands.add_parser("map")
    one.add_argument("address", type=lambda text: int(text, 0))
    one.add_argument("--out")
    one.set_defaults(run=show_map)
    for name, run in (("events", show_events), ("camera", show_camera)):
        one = commands.add_parser(name)
        one.add_argument("mission", type=int)
        one.add_argument("area", type=int)
        one.add_argument("--lines", type=int, default=400)
        one.set_defaults(run=run)
    one = commands.add_parser("free")
    one.add_argument("--least", type=int, default=1024)
    one.set_defaults(run=show_free)
    args = parser.parse_args()
    args.run(Levels(), args)


if __name__ == "__main__":
    main()
