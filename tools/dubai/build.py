#!/usr/bin/env python3
"""Build "Metal Slug 8: Dubai": eleven new maps as a mod, drawn by the programs in this folder.

  python tools/dubai/build.py                  draws what has changed, then writes mods/metal-slug-8-dubai
  python tools/dubai/build.py downtown marina  only these maps; the other missions stay the original's
  python tools/dubai/build.py --test           also a changed copy of the ROM set in build/dubai/rom, for the machine player

The pictures are new. The event scripts hold a few numbers of enemies from the ROM set.
"""
import argparse
import hashlib
import importlib
import pickle
import shutil
import struct
import sys
from pathlib import Path

import art
import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(HERE.parent)]
from convert import TileBank, cells, quantize, rom_tile          # noqa: E402
from level_tool import Levels                                    # noqa: E402
from mod_tool import MODS, ROMS, ROOT                            # noqa: E402

NAME = "metal-slug-8-dubai"
OUT = ROOT / "build/dubai"
STAGES = 0x8ED3C
MAPS = ["downtown", "marina", "jlt", "desert", "alquoz", "jumeirah", "burj", "helipad", "beach", "metro", "ruins", "factory"]
MISSIONS = [[0], [8, 1], [9, 2], [10, 3], [11, 4], [5, 6, 7]]       # which maps a mission has, in their order
DEMOS = {0: 0x8EEB2, 1: 0x8EEC8}                         # the areas that the attract sequence plays, for map 0 and map 1: list 7, second and third
EVENT_WORDS = [0x00, 0x04, 0x10, 0x14, 0x18, 0x24, 0x28, 0x2C, 0x08, 0x0C, 0x1C, 0x20]     # the entry of the pointer table at 0xE0000 that each map takes over
FAR_LAYER = 0x10E644
MAIN_PALETTES, FAR_PALETTES, FIRST_SLOT = 62, 26, 0x10
TILES = (0x33100, 0x40000)          # tiles of the cartridge that hold nothing
# Room in P2: empty, or maps of Missions 2 and 6 that no other scene shows.
ROOM_P2 = [(0x2C2E80, 0x2DFF00), (0x224E2C, 0x23AF10), (0x281D10, 0x293214), (0x26CAF4, 0x279664), (0x2B7D48, 0x2C1878),
           # and maps of Missions 3 and 5 that only the developers' menu shows (lists 10 and 14)
           (0x23AF10, 0x2405A0), (0x2425D8, 0x24C2D8), (0x2643F4, 0x267028), (0x26713C, 0x26CAF4),
           (0x293214, 0x2988A4), (0x29A8DC, 0x2A3BDC), (0x2AFE48, 0x2B2A7C), (0x2B2B90, 0x2B7D48)]
ROOM_SPRITES = [(0x19D100, 0x1FFF00)]                      # sprites have to lie in the first half of P2; nothing is there
ROOM_P1 = [(0x0D7B60, 0x0DFE00), (0x0FA540, 0x0FFF00)]
BESIDE = 8                          # columns after a map's end, that only the wide picture shows: the last ones mirrored


class Room:
    def __init__(self, blocks):
        self.blocks = [list(b) for b in blocks]

    def take(self, size, align=4):
        for block in self.blocks:
            at = (block[0] + align - 1) // align * align
            if at + size <= block[1]:
                block[0] = at + size
                return at
        raise SystemExit(f"no room for {size} bytes: {[(hex(a), b - a) for a, b in self.blocks]}")


def draw(name):
    """The map in pieces, from build/dubai if the programs have not changed since."""
    sources = b"".join((HERE / f).read_bytes() for f in ("paint.py", "kit.py", "kit2.py", "sky.py", "convert.py", "art.py", f"{name}.py"))
    if name == "finale":
        sources += (art.HERE / "finale-wreck.png").read_bytes()
    for f in art.pictures(name) + (art.pictures("burj") if name == "helipad" else []):
        sources += f.read_bytes()
    mark = hashlib.sha256(sources + bytes([MAIN_PALETTES, FAR_PALETTES])).hexdigest()
    keep = OUT / f"{name}.pickle"
    if keep.exists():
        data = pickle.loads(keep.read_bytes())
        if data["mark"] == mark:
            return data
    print(f"drawing {name} ...", flush=True)
    m = importlib.import_module(name)
    back = m.far()
    scene = m.main()
    frames, solid = scene.finish(**m.KEY)
    a = quantize(frames, solid, getattr(m, "MAIN_COLOURS", MAIN_PALETTES) - {"helipad": 2, "downtown": 1}.get(name, 0))    # slots that belong to the boss
    b = quantize([back], np.ones(back.shape[:2], bool), getattr(m, "FAR_COLOURS", FAR_PALETTES), dither=0.045)
    data = dict(mark=mark, main=a[:3], far=b[:3], size=(scene.w // 16, scene.h // 16), far_size=(back.shape[1] // 16, back.shape[0] // 16))
    keep.write_bytes(pickle.dumps(data))
    for part, picture, columns in ((a, "game", scene.w // 16), (b, "far", back.shape[1] // 16)):
        show(part, columns).save(OUT / f"{name}-{picture}.png")
    print(f"  colour error {a[3]:.4f} and {b[3]:.4f}", flush=True)
    return data


def show(part, columns, picture=0):
    numbers, chosen, palettes = part[:3]
    rows = len(numbers) // columns
    table = np.array([[(255, 0, 255)] + [tuple(int(v) * 255 // 31 for v in c) for c in p] for p in palettes], np.uint8)
    pixels = table[chosen[:, None], numbers[:, picture]]
    pixels = pixels.reshape(columns, rows, 16, 16, 3).transpose(1, 2, 0, 3, 4).reshape(rows * 16, columns * 16, 3)
    return Image.fromarray(pixels)


def ground_shapes(columns, rows, platforms, raises=()):
    """Four bytes for every cell of 16 x 16. 0x0B is ground, 0x3B can be passed from below; 1 to 4 rise and 6 to 9 fall, one in four."""
    grid = np.zeros((rows * 2, columns * 2), np.uint8)
    base = 28
    height = np.zeros(columns * 2, int)
    kind = np.full(columns * 2, 0x0B, int)
    for x0, x1, high, (left, right) in raises:
        a, b, h = x0 // 8, x1 // 8, high // 8
        for c in range(a, b):
            up = (c - a) // 4 if left else h
            down = (b - 1 - c) // 4 if right else h
            if up < h and up <= down:
                height[c], kind[c] = up + 1, 1 + (c - a) % 4
            elif down < h:
                height[c], kind[c] = down + 1, 9 - (b - 1 - c) % 4
            else:
                height[c] = h
    for c in range(columns * 2):
        grid[base - height[c], c] = kind[c]
    for x0, x1, y in platforms:
        assert x0 % 2 == 0 and y % 8 == 0, (x0, y)
        grid[y // 8, (x0 + 4) // 8:(x1 + 4) // 8] = 0x3B
    out = []
    for c in range(columns):
        for r in range(rows):
            out.append(int.from_bytes(bytes([grid[2 * r, 2 * c], grid[2 * r, 2 * c + 1], grid[2 * r + 1, 2 * c], grid[2 * r + 1, 2 * c + 1]]), "big"))
    return out


class Patch:
    """Everything that changes, as addresses with bytes."""
    def __init__(self):
        self.parts, self.fix = [], {}

    def put(self, address, data):
        assert address % 2 == 0 and len(data) % 2 == 0
        self.parts.append((address, bytes(data)))

    def longs(self, address, values):
        self.put(address, struct.pack(f">{len(values)}I", *values))


def words(*values):
    return struct.pack(f">{len(values)}H", *(v & 0xFFFF for v in values))


def long(value):
    return struct.pack(">I", value)


def camera(palettes, main, far, width, up, extra=b"", second=False, after=b""):
    """second: the map lies on the second layer, for the bomber, whose hull is the first one."""
    layer = lambda number: long(number)
    MAIN_LAYER, EMPTY_LAYER = (0x10D5BE, 0x10C538) if second else (0x10C538, 0x10D5BE)
    out = words(0x08, 8, 0, 0)
    out += words(0x00, 8) + long(palettes)
    out += words(0x2C, 8, 0x80, 0x180)
    out += words(0x30, 6, 5)                                       # how fast lights blink
    out += words(0x0C, 20) + layer(MAIN_LAYER) + words(0, 0x11) + long(main) + long(0)
    out += words(0x0C, 20) + layer(FAR_LAYER) + words(0, 0x11) + long(far) + long(0)
    out += words(0x10, 14) + layer(MAIN_LAYER) + words(0x100, 0x100, 0x300)
    out += words(0x10, 14) + layer(FAR_LAYER) + words(0x80, 0x80, 0x300)
    out += words(0x10, 14) + layer(EMPTY_LAYER) + words(0x100, 0x100, 0x300)     # empty: only bosses use it
    for command in (0x14, 0x18):
        for number in (MAIN_LAYER, FAR_LAYER):
            out += words(command, 8) + layer(number)
    out += words(0x28, 12, 0, 0, 0, up)
    out += extra
    out += words(0x24, 6, width * 16 - 320) + after + words(0x40, 4)
    return out


def ending(rom, patch, bank, p1, p2, sprites):
    """The scene behind the staff roll, and the name of this game in it."""
    import finale
    import events
    from mod_tool import Rom
    record = stage(rom, patch, bank, p1, p2, "finale")
    patch.put(0x8EEFC, record[:16])                          # its script stays entry 0x38 of the table
    script = finale.script((ROMS / "241-p1.be.bin").read_bytes(), events.NEW, events.PARTY)
    at = p1.take(len(script))
    patch.put(at, script)
    patch.put(0xE0038, long(at))
    finale.name(Rom(), patch, bank, sprites)


def beside(values, rows, flip):
    """The map with its last columns once more, mirrored, so that the wide picture has no old columns beside the last fight."""
    last = [values[at:at + rows] for at in range(len(values) - rows, len(values) - rows * (BESIDE + 1), -rows)]
    return values + [flip(v) for column in last for v in column]


def turned(cell):
    return cell ^ 1 if cell else 0


def turned_shape(shape):
    """Four pieces of ground, mirrored; no slopes may lie at a map's end."""
    a, b, c, d = shape.to_bytes(4, "big")
    assert all(v in (0, 0x0B, 0x3B) for v in (a, b, c, d))
    return int.from_bytes(bytes([b, a, d, c]), "big")


def stage(rom, patch, bank, p1, p2, index):
    name = index if index == "finale" else MAPS[index]
    m = importlib.import_module(name)
    data = draw(name)
    before = bank.next
    colours = data["main"][2] + data["far"][2]
    at = p2.take(32 * len(colours), 32)
    patch.put(at, b"".join(words(0x8000, *((int(r) << 10 | int(g) << 5 | int(b)) for r, g, b in p)) for p in colours))
    first = (at - 0x200000) // 32
    fixed = [(0x5E, HULL)] if getattr(m, "SECOND", False) else []            # colours of a boss that is a map itself
    if name == "helipad":
        fixed += [(0x23, 0x505), (0x38, 0x10E)]              # the last ship fades these two: they have to hold something, and nothing of mine
    slots = [slot for slot in range(FIRST_SLOT, 0x80) if slot not in dict(fixed)]
    slots = slots[:len(colours)]
    assert slots[-1] < 0x68                                  # from there on the game gives them out itself
    fades = p1.take(6 * (len(colours) + len(fixed)) + 8)
    patch.put(fades, b"".join(words(slot, first + i, 0) for i, slot in enumerate(slots)) + b"".join(words(a, b, 0) for a, b in fixed) + words(0xFF, first, 0) + words(0xFFFF))
    descriptors = []
    for part, own in (("main", slots), ("far", slots[len(data["main"][2]):])):
        columns, rows = data["size" if part == "main" else "far_size"]
        values = cells(bank, data[part][0], data[part][1], own)
        if part == "main" and hasattr(m, "pieces"):
            columns = m.WIDTH // 16
            broken, ground = m.pieces(values, ground_shapes(columns, rows, m.PLATFORMS), rows)
            values = values[:columns * rows]
            patch.longs(0x27A324, broken)
            patch.longs(0x2C2538, ground)
        more = part == "main" and columns * 16 == m.WIDTH
        ground = ground_shapes(columns, rows, m.PLATFORMS, getattr(m, "RAISED", ())) if part == "main" else []
        if more:
            values, columns = beside(values, rows, turned), columns + BESIDE
            ground = beside(ground, rows, turned_shape) if ground else []
        where = p2.take(4 * len(values))
        patch.longs(where, values)
        terrain = 0
        if ground:
            terrain = p2.take(4 * len(ground))
            patch.longs(terrain, ground)
        here = p1.take(12)
        patch.put(here, long(where) + long(terrain) + words(columns, rows))
        descriptors.append(here)
    script = camera(fades, *descriptors, m.WIDTH // 16, getattr(m, "UP", 0x18), getattr(m, "EXTRA", b""), getattr(m, "SECOND", False), getattr(m, "AFTER", b""))
    camera_at = p1.take(len(script))
    patch.put(camera_at, script)
    if name == "finale":
        return long(LAYERS) + long(camera_at) + long(0) + long(0)
    import events
    script = events.build(rom, name, index)
    events_at = p1.take(len(script))
    patch.put(events_at, script)
    patch.put(0xE0000 + EVENT_WORDS[index], long(events_at))
    places = b"".join(words(x, 0x0101, 0x68, y, mode, 0x1000) for x, y, mode in getattr(m, "RESTARTS", ((0, 0x100, 3 if index else 2), (0, 0x100, 0)))) + words(0xFFFF)
    places_at = p1.take(len(places))
    patch.put(places_at, places)
    print(f"{name}: {bank.next - before} tiles, {len(colours)} palettes, {len(script)} bytes of events")
    order = rom.l(rom.l(STAGES + 4 * 4))          # the order of the layers, of a mission with these two
    return long(LAYERS) + long(camera_at) + long(0) + long(places_at) + words(EVENT_WORDS[index], m.TUNE if hasattr(m, "TUNE") else (0x21, 0x22, 0x24, 0x25, 0x26, 0x28, 0x27, 0x2B, 0x22, 0x24, 0x25, 0x26)[index]) + bytes([0, 0])


LAYERS = 0
HULL = 0x26


def build(rom, chosen):
    global LAYERS
    patch, bank, p1, p2 = Patch(), TileBank(*TILES), Room(ROOM_P1), Room(ROOM_P2)
    # What lies on what, from the front: objects, the map, objects behind it, the empty layer, the town far away.
    order = words(4, 0, 8, 2, 0x10, 0xC538, 6, 1, 0x60, 8, 2, 0x10, 0xD5BE, 8, 2, 0x10, 0xE644, 0, 3)
    LAYERS = p1.take(len(order))
    patch.put(LAYERS, order)
    import cast
    import events
    import sheets
    patch.put(0x900D4 + events.NEW, long(cast.HANDLERS))       # and the original's bomber gives its place to all the new actors
    sprites = Room(ROOM_SPRITES)
    cast.write(patch, bank, p1, p2, sprites, sheets.KINDS)
    patch.put(0x904D0, long(0x9F5CC))             # the event actor 03FC becomes the one that closes a part of a mission without a word
    for mission, maps in enumerate(MISSIONS):
        maps = [i for i in maps if MAPS[i] in chosen]
        if not maps:
            continue
        made = {i: stage(rom, patch, bank, p1, p2, i) for i in maps}
        records = b"".join(made.values()) + long(0xFFFFFFFF)
        at = p1.take(len(records))
        patch.put(at, records)
        patch.put(STAGES + 4 * mission, long(at))
        for shown in set(maps) & set(DEMOS):
            import events
            script = events.build(rom, "demo_" + MAPS[shown], shown)
            script_at, entry = p1.take(len(script)), rom.w(DEMOS[shown] + 16)
            patch.put(script_at, script)
            patch.put(0xE0000 + entry, long(script_at))      # what the original's demo had there
            patch.put(DEMOS[shown], made[shown][:16] + words(entry) + made[shown][18:0x16])
    ending(rom, patch, bank, p1, p2, sprites)
    import music
    patch.put(0xDFF40, words(*music.boss_tunes()))
    from mod_tool import Rom
    light_beam(Rom(), patch, bank)
    dirt(patch)
    from title import title
    title(Rom(), patch, bank)
    print(f"{bank.next - bank.first} of {bank.end - bank.first} tiles; left in P1 and P2: {sum(b - a for a, b in p1.blocks)}, {sum(b - a for a, b in p2.blocks)} bytes")
    return patch, bank


# What flies up when something explodes or comes out of the ground: the original has a colour for every mission.
# Dark and light palette of a mission, brightest and darkest colour here.
DIRT = {(0x14B, 0x151): ("#e8ffff", "#0c3850"),              # Marina: spray
        (0x14C, 0x152): ("#c8d8f0", "#141c30"),              # JLT: wet streets
        (0x14A, 0x150): ("#f8dc94", "#4c3410"),              # desert: sand
        (0x14E, 0x154): ("#ecdfc4", "#3c3020"),              # Jumeirah Road
        (0x14F, 0x155): ("#f4e4b8", "#3c2c14")}              # Burj Al Arab


def dirt(patch):
    for (dark, light), ends in DIRT.items():
        bright, deep = (np.array([int(c[i:i + 2], 16) for i in (1, 3, 5)], float) for c in ends)
        colour = lambda t: words(int("".join(f"{int(v) >> 3:05b}" for v in deep + (bright - deep) * t), 2))
        for i in range(8):
            patch.put(0x200000 + 32 * dark + 2 * (1 + i), colour(i / 8))
        patch.put(0x200000 + 32 * dark + 30, colour(1))
        for i in range(6):
            patch.put(0x200000 + 32 * light + 2 * (1 + i), colour(0.85 - 0.85 * i / 5))
        patch.put(0x200000 + 32 * light + 20, colour(1))


def light_beam(rom, patch, bank):
    """The last ship's ray shows the original's fields through it, and a piece of their ground below. Now it is light, half to be seen through."""
    colours = [sum(rom.palette(0x10A)[i]) for i in range(1, 16)]
    ramp = [int(i) + 1 for i in np.argsort(colours)][6:]
    y, x = np.mgrid[0:16, 0:16]
    for code in range(0x16C5C, 0x16E34):
        wave = np.sin((y + code * 5) / 16 * 2 * np.pi) + np.sin((x * 2 + code * 3) / 16 * 2 * np.pi)
        numbers = np.array(ramp)[np.clip(((wave + 2) / 4 * len(ramp)).astype(int), 0, len(ramp) - 1)]
        bank.data[code] = np.where((x + y) % 2, numbers, 0).astype(np.uint8).reshape(256)
    for code in range(0x16E34, 0x16E46):
        bank.data[code] = np.zeros(256, np.uint8)
    for sprite in (0x187010, 0x187230):                      # two of its sprites borrow a tile from elsewhere
        at, end = sprite + 8, sprite + 8 + 2 * 30
        for where in range(at, end, 2):
            if rom.word(where - 0x100000) == 0x57FD:
                patch.put(where, words(0x6D00))


def write_mod(patch, bank):
    folder = MODS / NAME
    folder.mkdir(parents=True, exist_ok=True)
    lines = ["name = Metal Slug 8: Dubai", "author = 0xDonnie", "version = 1",
             "about = Eleven new maps in the Dubai of the future, with androids and six new bosses.", "", "# Made by tools/dubai/build.py."]
    for address, data in patch.parts:
        for at in range(0, len(data), 64):
            piece = data[at:at + 64]
            values = struct.unpack(f">{len(piece) // 2}H", piece)
            lines.append(f"word 0x{address + at:06X} = " + ", ".join(f"0x{v:X}" for v in values))
    codes = sorted(bank.data)
    greys = [255, 0, 255] + [v for i in range(1, 16) for v in (i * 17,) * 3]
    for old in folder.glob("tiles-*.png"):
        old.unlink()
    runs, start = [], 0
    for i in range(1, len(codes) + 1):
        if i == len(codes) or codes[i] != codes[i - 1] + 1:
            runs.append(codes[start:i])
            start = i
    number = 0
    for run in runs:
        for at in range(0, len(run), 4096):
            part = run[at:at + 4096]
            across = min(64, len(part))
            whole = part[:len(part) // across * across]
            for piece in (whole, part[len(whole):]):
                if not piece:
                    continue
                w = min(across, len(piece))
                pixels = np.stack([bank.data[c] for c in piece]).reshape(-1, w, 16, 16).transpose(0, 2, 1, 3).reshape(-1, w * 16)
                image = Image.fromarray(pixels, "P")
                image.putpalette(greys)
                image.save(folder / f"tiles-{number:03}.png", optimize=True)
                lines.append(f'tiles 0x{piece[0]:X}-0x{piece[-1]:X} = "tiles-{number:03}.png"')
                number += 1
    if patch.fix:                                          # the text layer: the little logo
        codes = sorted(patch.fix)
        assert codes == list(range(codes[0], codes[0] + 96))
        pixels = np.stack([patch.fix[c] for c in codes]).reshape(3, 32, 8, 8).transpose(0, 2, 1, 3).reshape(24, 256)
        image = Image.fromarray(pixels.astype(np.uint8), "P")
        image.putpalette(greys)
        image.save(folder / "letters.png", optimize=True)
        lines.append(f'fix 0x{codes[0]:X}-0x{codes[-1]:X} = "letters.png"')
    import voices
    lines += ["", *voices.write(folder)]
    import music
    lines += music.lines(folder)
    extra = HERE / "extra.txt"
    if extra.exists():
        lines += ["", *extra.read_text(encoding="ascii").splitlines()]
    (folder / "mod.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print(folder)


def write_test_rom(patch, bank, name):
    folder = OUT / name
    folder.mkdir(parents=True, exist_ok=True)
    for source in ROMS.iterdir():
        target = folder / source.name
        if not target.exists():
            shutil.copyfile(source, target)
    p1, p2 = bytearray((ROMS / "241-p1.be.bin").read_bytes()), bytearray((ROMS / "241-p2.be.bin").read_bytes())
    for address, data in patch.parts:
        if address < 0x100000:
            p1[address:address + len(data)] = data
        else:
            p2[address - 0x100000:address - 0x100000 + len(data)] = data
    c = [bytearray((ROMS / f"241-c{n}.c{n}").read_bytes()) for n in (1, 2, 3, 4)]
    for code, numbers in bank.data.items():
        odd, even = rom_tile(numbers)
        at, pair = (code & 0x1FFFF) * 64, (code >> 17) * 2
        c[pair][at:at + 64], c[pair + 1][at:at + 64] = odd, even
    for n in range(4):
        (folder / f"241-c{n + 1}.c{n + 1}").write_bytes(c[n])
    (folder / "241-p1.be.bin").write_bytes(p1)
    (folder / "241-p2.be.bin").write_bytes(p2)
    print(folder)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("maps", nargs="*", default=[], help=" ".join(MAPS))
    parser.add_argument("--test", action="store_true")
    parser.add_argument("--no-mod", action="store_true")
    parser.add_argument("--quick", action="store_true", help="test ROM set with only the last fight of every map, in build/dubai/quick")
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    chosen = args.maps or [m for m in MAPS if (HERE / f"{m}.py").exists()]
    rom = Levels()
    if args.quick:
        import events
        events.QUICK = True
    patch, bank = build(rom, chosen)
    if not args.no_mod and not args.quick:
        write_mod(patch, bank)
    if args.test or args.quick:
        write_test_rom(patch, bank, "quick" if args.quick else "rom")


if __name__ == "__main__":
    main()
