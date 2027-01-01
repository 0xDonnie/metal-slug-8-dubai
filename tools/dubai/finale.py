"""The last scene, behind the staff roll: sunrise over Dubai after the storm. The four heroes watch it from a terrace beside the beaten genie,
then the camera goes slowly along the coast. Pictures: art/finale-*.png; actors: `party` and `spark` in src/recomp/dubai_actors.cpp."""
import struct

import numpy as np
from PIL import Image

import art
from kit2 import *
from paint import Scene

NAME, WIDTH = "finale", 1056                               # the camera goes 736 to the right, the town behind it half as fast
KEY = dict(key="#ffd0a0", ambient="#6c5890", shadow=0.55, bloom=0.7, edge=0.4)
MAIN_COLOURS, FAR_COLOURS = 38, 48                          # palettes: the town needs more than the terrace
BEYOND = 128                                               # more of the town than the original's screen shows
END = 640                                                  # here the terrace is over
SCRIPT, SCRIPT_END = 0xEA390, 0xEA8E0                      # the original's staff roll
WAIT = 300                                                 # frames until the first line
MUSIC = 0x30                                               # and until the tune, which the original starts after 0xFE


def beyond(town):
    """The coast behind the last hotel, which only the wide picture shows: the town between the palm and the high tower, mirrored."""
    first = 433
    out = town[:, first - BEYOND:first][:, ::-1].copy()
    rows = np.arange(232)
    curve = lambda x: np.stack([np.polyval(np.polyfit(rows[:85], np.median(town[:85, x - 8:x, c], 1), 2), rows) for c in range(3)], 1)
    more = (curve(688) - curve(first)) * np.clip((130 - rows) / 45, 0, 1)[:, None]
    out = np.clip(out + more[:, None] * np.clip(1 - np.arange(BEYOND) / 160, 0, 1)[None, :, None], 0, 1)        # the sky takes over the colours it had
    for d in range(30):                                    # the island's end
        half = 13 * np.sqrt(1 - (d / 30) ** 2)
        y0, y1 = int(round(207 - half)), int(round(208 + half * 0.95))
        back = abs((d + 14) % 28 - 14)                     # there and back again in its last columns
        shift = int(round(220 - 0.35 * back)) - y1
        out[y0:y1, d] = town[y0 + shift:y1 + shift, 687 - back]
    return out


def far():
    p = np.array(Image.open(art.pictures(NAME)[0]).convert("RGB"), np.float32) / 255
    h, w, _ = p.shape
    for y in range(h):                                     # the captured picture has round corners
        for x in (*range(22), *range(w - 22, w)):
            cx, cy = min(x, w - 1 - x), min(y, h - 1 - y)
            if cx < 22 and cy < 22 and (22 - cx) ** 2 + (22 - cy) ** 2 > 18 ** 2:
                p[y, x] = p[y, 24 if x < 22 else w - 25]
    p = p[2:-2, 2:-2]
    small = np.stack([np.asarray(Image.fromarray(p[..., i]).resize((688, 232), Image.LANCZOS)) for i in range(3)], 2)
    small = np.concatenate([small, beyond(small)], 1)
    out = np.empty((288, 688 + BEYOND, 3), np.float32)
    out[16:248], out[:16], out[248:] = small, small[:1], small[:-41:-1] * np.linspace(0.92, 0.6, 40)[:, None, None]      # below: the water goes on
    x = np.clip((np.arange(688 + BEYOND) - 190) / 200, 0, 1)[None, :, None]            # a little darker where the names pass, to read them well
    return np.clip(out * (1 - 0.24 * x), 0, 1)


def main():
    s = Scene(WIDTH, 288, 117)
    ground(s, 0, END, "#8c7c94", kerb="#5c4c74", low="#241c40", glow="#ffb060", tile=60)
    railing(s, 0, END, colour="#d8c0c8", h=18)
    for x in range(0, END + 1, 160):                       # posts with a lamp
        s.rect(x - 4, WALL - 26, 9, 32, "#a890b0", 16, texture="grain", amount=0.08)
        s.rect(x - 3, WALL - 30, 7, 4, "#fff0c0", 17, light="#ffc070", glow=0.8)
    s.rect(END - 6, WALL - 30, 6, 78, "#6c5c84", 30, texture="grain", amount=0.1)
    soot(s, 452, 240, 130, 12, 0.6)
    s.paste(art.front("finale-wreck", 0, 999, 0.235, 517, grade=(1.0, 0.94, 0.96)), 336, 250, 20)
    return s


PLATFORMS = []


def script(rom, new, party):
    """The original's roll, which begins a little later and has the heroes before it."""
    old = rom[SCRIPT:SCRIPT_END]
    assert old[:4] == bytes.fromhex("01040000") and old[-6:] == bytes.fromhex("010400a50300")
    spawn = struct.pack(">BB7H", 7, 16, 0x0008, new, 0, 0x40, party, 0, 0)
    return old[:14] + struct.pack(">H", MUSIC) + spawn + struct.pack(">BBH", 1, 4, WAIT) + old[16:]


# ---- the name of the game in the roll, in the roll's own letters ----
SHAPES = {"B": ("############..", "#############.", "####....#####.", "####....#####.", "####....####..", "###########...", "###########...", "####....####..",
                "####.....####.", "####.....####.", "####.....####.", "####....#####.", "#############.", "############.."),
          "8": ("..#########...", ".###########..", "#####...#####.", "####.....####.", "####.....####.", ".####...####..", "..#########...", ".###########..",
                "#####...#####.", "####.....####.", "####.....####.", "#####...#####.", ".###########..", "..#########...")}
LETTERS = dict(zip("METALSUG2HNDFPIROKCZ", range(0x17FFC, 0x18010)))


def letter(rom, name):
    if name in LETTERS:
        return np.asarray(rom.tile(LETTERS[name]), np.uint8)
    out = np.zeros((16, 16), np.uint8)
    there = np.array([[c == "#" for c in row] for row in SHAPES[name]])
    for dy in range(3):
        for dx in range(3):
            out[dy:dy + 14, dx:dx + 14][there] = 1
    rows = [(15, 15)] * 6 + [(15, 8), (8, 8), (8, 7), (7, 7), (7, 6), (6, 6), (6, 5), (5, 5)]
    for y in range(14):
        for x in range(14):
            if there[y, x]:
                out[y, x] = rows[y][x % 2]
    return out


def name(rom, patch, bank, sprites):
    """METAL SLUG 8 and DUBAI below it, instead of METAL SLUG 2."""
    pieces = []
    for text, x, y in (("METAL", -88, 16), ("SLUG", 0, 16), ("8", 72, 16), ("DUBAI", -40, -4)):
        codes = [bank.add([letter(rom, c).reshape(256)])[0] for c in text]
        assert all(0x30000 <= c < 0x40000 for c in codes)
        pieces.append(struct.pack(f">hhBB{len(codes)}H", x, y, len(codes), 1, *(c & 0xFFFF for c in codes)))
    record = struct.pack(">BB", len(pieces), 0x30) + b"".join(pieces)
    at = sprites.take(len(record), 2)
    patch.put(at, record)
    patch.put(0x20530 + 4, struct.pack(">I", at))
