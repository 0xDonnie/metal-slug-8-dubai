"""The title: the 2 becomes an 8, the line below becomes DUBAI. METAL SLUG and the copyright line stay as they are.

The logo is three maps of 20 x 16 cells, each with a palette of its own: the orange letters, their black depth, and the number.
"""
import struct
from pathlib import Path

import numpy as np
from PIL import Image

HERE = Path(__file__).resolve().parent
LETTERS, DEPTH, NUMBER = 0x37B618, 0x37BB18, 0x37CA18
PALETTE = {LETTERS: 0xDD, DEPTH: 0xDE, NUMBER: 0xDC}
SLOT = {LETTERS: 0x21, DEPTH: 0x22, NUMBER: 0x20}
BLANK = 0x2F9
WIDTH, HEIGHT = 320, 256


def read(rom, address):
    """The colour numbers of a map of the logo."""
    out = np.zeros((HEIGHT, WIDTH), np.uint8)
    for c in range(20):
        for r in range(16):
            at = address - 0x200000 + 4 * (c * 16 + r)
            code = rom.word(at) | (rom.p2[at + 3] & 0xF0) << 12
            if code != BLANK:
                out[r * 16:r * 16 + 16, c * 16:c * 16 + 16] = rom.tile(code, rom.p2[at + 3] & 3)
    return out


def write(patch, bank, address, numbers):
    values = []
    for c in range(20):
        for r in range(16):
            code, _ = bank.add([numbers[r * 16:r * 16 + 16, c * 16:c * 16 + 16].reshape(256).astype(np.uint8)])
            code = code or BLANK
            values.append((code & 0xFFFF) << 16 | SLOT[address] << 8 | code >> 12 & 0xF0)
    patch.longs(address - 0x100000, values)                  # as the mods count: P2 begins at 0x100000


def lettering(box, size):
    """A part of the picture art/title-1.png, cut free: (colours 0..255, cover)."""
    p = np.asarray(Image.open(HERE / "art/title-1.png").convert("RGB").crop(box), np.float32)
    away = (np.minimum(p[..., 0], p[..., 2]) - p[..., 1] > 90) & (p[..., 0] > 120)
    cover = (~away).astype(np.float32)
    if box[0] < 100:
        cover[130:, 742:] = 0                               # the tip of the 8
    else:
        cover[:180, :24] = 0                                # the top of the I
    shrink = lambda a: np.asarray(Image.fromarray(a.astype(np.float32)).resize(size, Image.BOX))
    a = shrink(cover)
    c = np.stack([shrink(p[..., i] * cover) for i in range(3)], 2) / np.maximum(a, 0.01)[..., None]
    return c, a > 0.5


def grow(mask, dx, dy):
    out = np.zeros_like(mask)
    h, w = mask.shape
    out[max(dy, 0):h + min(dy, 0), max(dx, 0):w + min(dx, 0)] = mask[max(-dy, 0):h - max(dy, 0), max(-dx, 0):w - max(dx, 0)]
    return out


def ink(colours, mask, table):
    """The nearest of these colours for every pixel of the mask: its place in the table."""
    out = np.zeros(mask.shape, np.uint8)
    away = ((colours[mask][:, None] - np.asarray(table, float)[None]) ** 2 * (0.6, 1, 0.8)).sum(2)
    out[mask] = away.argmin(1)
    return out


def flying(patch, bank, rim):
    """The grey number that falls on the title in the attract sequence: large while it flies, then in its place."""
    grey = lambda c, a, k: np.where(a, np.clip(((c @ (0.3, 0.55, 0.15)) / 215 * 9 + 5 + k).round(), 2, 14), 0).astype(np.uint8)
    at = 0x15094C                                           # in the room of the large 2; its place is known to two scripts
    records = []
    for (w, h, columns, rows, x, y), behind in (((208, 303, 14, 24, -112, 160), None), ((122, 178, 8, 12, -72, 90), rim[26:204, 188:310])):
        c, a = lettering(EIGHT, (w, h))
        numbers = np.zeros((rows * 16, columns * 16), np.uint8)
        left = 6 if columns == 8 else 14
        whole = np.zeros(numbers.shape, bool)
        whole[:h, columns * 16 - w - (6 if columns == 8 else 0):][:, :w] = a
        body = np.zeros_like(numbers)
        body[whole] = grey(c, a, 0)[a]
        for k in range(left, 0, -1):
            shifted = grow(whole, -k, k // 2)
            numbers[shifted] = 1 if k == left else 3
        numbers[whole] = body[whole]
        if behind is not None:
            numbers[:h, columns * 16 - w - 6:][:, :w][behind] = 0
        codes = [bank.add([numbers[r * 16:r * 16 + 16, q * 16:q * 16 + 16].reshape(256)])[0] for q in range(columns) for r in range(rows)]
        assert all(code == 0 or code >> 16 == 3 for code in codes)
        record = struct.pack(">BB", (rows + 11) // 12, 0x30)          # sixteen tiles are the highest that a piece can be
        for top in range(0, rows, 12):
            part = [codes[q * rows + r] for q in range(columns) for r in range(top, top + 12)]
            record += struct.pack(">hhBB", x, y - top * 16, columns, 12) + struct.pack(f">{len(part)}H", *((code or 0x3F000) & 0xFFFF for code in part))
        patch.put(at, record)
        records.append(at)
        at += len(record)
    assert at <= 0x150D7A
    bank.data[0x3F000] = np.zeros(256, np.uint8)
    patch.put(0x77326, struct.pack(">I", records[0]))
    for place in (0x7737C, 0x77426):
        patch.put(place, struct.pack(">I", records[1]))


def small(rom, patch, colours, cover):
    """The little logo over the demos, on the text layer: 12 x 8 tiles in two palettes."""
    blocks = [[0, 2, 4, 6, 8, 0x40], [0xA, 0xC, 0xE, 0x20, 0x22, 0x42], [0x24, 0x26, 0x28, 0x2A, 0x2C, 0x44], [0x48, 0x4A, 0x4C, 0x4E, 0x2E, 0x46]]
    logo, second = np.zeros((64, 96), np.uint8), np.zeros((64, 96), bool)
    places = [(0xC00 + code + dx + 16 * dy, bx * 16 + dx * 8, by * 16 + dy * 8) for by, line in enumerate(blocks) for bx, code in enumerate(line) for dy in (0, 1) for dx in (0, 1)]
    for code, x, y in places:
        logo[y:y + 8, x:x + 8] = rom.fix_tile(code)
        second[y:y + 8, x:x + 8] = code >= 0xC40
    letters = np.where(second, (logo >= 2) & (logo <= 4), (logo >= 2) & (logo <= 8))
    letters[51:] = False
    keep = np.zeros_like(letters)
    for dx in (-1, 0, 1, 2):
        for dy in (-1, 0, 1, 2):
            keep |= grow(letters, -dx, dy)
    logo[~keep | (~letters & (logo > 1))] = 0
    logo[keep & ~letters] = 1
    table = [(10, 14, 50), (8, 60, 200), (10, 104, 232), (10, 160, 240), (30, 214, 240), (90, 236, 240), (200, 250, 250)]
    for (box, x, y, w, h) in ((EIGHT, 55, 2, 40, 58), (WORD, 1, 52, 46, 11)):
        c, a = lettering(box, (w, h))
        whole = np.zeros_like(letters)
        whole[y:y + h, x:x + w] = a
        for dx, dy in ((-1, 0), (-1, 1), (0, 1), (1, 0), (0, -1)):
            logo[grow(whole, dx, dy) & (logo == 0)] = 1
        c = np.clip((c - 24) * 1.12, 0, 255)
        numbers = ink(c, a, table) + 9
        part = logo[y:y + h, x:x + w]
        free = a & ~keep[y:y + h, x:x + w]
        part[free] = numbers[free]
    for palette, first in ((0x96, 9), (0x97, 9)):
        patch.put(0x200000 + palette * 32 + 2 * first, struct.pack(">7H", *((int(r) * 31 // 255 << 10 | int(g) * 31 // 255 << 5 | int(b) * 31 // 255) for r, g, b in table)))
    patch.fix = {code: logo[y:y + 8, x:x + 8].copy() for code, x, y in places}


WORD, EIGHT = (8, 93, 784, 297), (760, 13, 1085, 352)


def title(rom, patch, bank):
    colours, cover = np.zeros((HEIGHT, WIDTH, 3), np.float32), np.zeros((HEIGHT, WIDTH), bool)
    for box, x, y, w, h in ((WORD, 20, 178, 118, 29), (EIGHT, 188, 26, 122, 178)):
        c, a = lettering(box, (w, h))
        colours[y:y + h, x:x + w][a] = c[a]
        cover[y:y + h, x:x + w] |= a
    letters, depth = read(rom, LETTERS) > 0, read(rom, DEPTH)
    rim = np.zeros_like(letters)                            # METAL SLUG lies in front, with a black rim
    for dx in range(-4, 3):
        for dy in range(-2, 4):
            rim |= grow(letters, dx, dy)
    rim[176:] = False
    rim[66:90, 212:224] = True                              # the gap between A and L
    whole = cover.copy()
    cover &= ~rim
    flat = Image.fromarray(colours[cover].astype(np.uint8)[None])
    few = flat.quantize(15, method=Image.MEDIANCUT, dither=Image.Dither.NONE)
    table = np.array(few.getpalette()[:45] + [0] * 45, float)[:45].reshape(15, 3)
    number = np.zeros((HEIGHT, WIDTH), np.uint8)
    number[cover] = np.asarray(few)[0] + 1
    five = np.clip((table * 31 / 255).round(), 0, 31).astype(int)
    patch.put(0x200000 + PALETTE[NUMBER] * 32, struct.pack(">16H", 0x8000, *((r << 10 | g << 5 | b) for r, g, b in five)))
    write(patch, bank, NUMBER, number)

    near = np.zeros_like(letters)
    for dx in range(-12, 5):
        for dy in range(-4, 9):
            near |= grow(letters, dx, dy)
    near[212:] = True                                       # the copyright line
    near[:, 272:] = False
    depth = np.where(near, depth, 0)
    depth[rim & whole & (depth == 0)] = 1
    for k in range(7, 0, -1):                               # its own depth, to the left and downwards like that of the letters
        shifted = grow(whole, -k, (k + 1) // 2) & (depth == 0)
        depth[shifted] = 3 if k > 5 else 1
    write(patch, bank, DEPTH, depth)
    flying(patch, bank, rim)
    small(rom, patch, colours, cover)
