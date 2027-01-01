"""The new enemies and bosses: from the drawn sheets in art/ to sprites of the cartridge, and the directory that src/recomp/dubai_actors.cpp reads.

  python tools/dubai/cast.py       build/dubai/cast.png shows every picture in its real size and colours, with its place of reference

A sheet has a few palettes; a picture is a list of parts, one for every palette it needs. x and y of a picture count from its anchor
(the feet of a walker, the middle of a flyer). Every picture faces left, like the original's.
"""
import hashlib
import pickle
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

HERE = Path(__file__).resolve().parent
OUT = HERE.parents[1] / "build/dubai"
DIRECTORY, HANDLERS = 0x0DFE00, 0x0DFF00            # P1: read by dubai_actors.cpp; the second one holds nothing, its addresses are names
MAGIC = 0x44554238                                  # "DUB8"
from boxes import BOXES                             # noqa: E402
KINDS = ["falcon", "kraken", "tentacle", "serpent", "scorpion", "giant", "genie", "android", "guard", "machines", "things", "heroes", "sparks", "racer"]


def sheet(name):
    """The picture as colours 0..1 and what is not magenta 0..1."""
    image = np.asarray(Image.open(HERE / "art" / f"{name}.png").convert("RGB"), np.float32) / 255
    r, g, b = image[..., 0], image[..., 1], image[..., 2]
    pink = np.clip((np.minimum(r, b) - g) / 0.92, 0, 1)           # 1 on the background, in between where an edge is mixed with it
    pink[np.minimum(r, b) - g < 0.30] = 0
    alpha = 1 - pink
    corner = np.maximum.reduce(image, 2) < 0.02                   # the captured picture has round corners
    for y in (slice(0, 22), slice(-22, None)):
        for x in (slice(0, 22), slice(-22, None)):
            alpha[y, x][corner[y, x]] = 0
    alpha[:, :4] = alpha[:, -3:] = alpha[:3] = alpha[-3:] = 0
    colour = (image - pink[..., None] * np.array([1, 0, 1], np.float32)) / np.maximum(alpha, 0.15)[..., None]
    return np.clip(colour, 0, 1), alpha


def shrink(colour, alpha, factor, turn=0):
    """Smaller by averaging, the colour weighted with what is there; then a hard edge."""
    h, w = alpha.shape
    size = (max(1, round(w * factor)), max(1, round(h * factor)))
    planes = [Image.fromarray((colour[..., i] * alpha).astype(np.float32)) for i in range(3)] + [Image.fromarray(alpha.astype(np.float32))]
    if turn:
        planes = [p.rotate(turn, Image.BICUBIC, expand=True) for p in planes]
        size = (max(1, round(planes[0].width * factor)), max(1, round(planes[0].height * factor)))
    r, g, b, a = (np.asarray(p.resize(size, Image.LANCZOS if factor < 1 else Image.BICUBIC)) for p in planes)
    solid = a > 0.5
    out = np.stack([r, g, b], 2) / np.maximum(a, 0.4)[..., None]
    soft = np.asarray(Image.fromarray((np.clip(out, 0, 1) * 255).astype(np.uint8)).filter(ImageFilter.UnsharpMask(1.0, 60, 2)), np.float32) / 255
    return soft, solid


def alone(alpha):
    """Without the bits of the neighbours that the box cuts off: what touches the edge of the box and is not the figure itself."""
    from scipy import ndimage
    label, n = ndimage.label(ndimage.binary_dilation(alpha > 0.5, iterations=2))
    if n < 2:
        return alpha
    biggest = np.bincount(label.ravel())[1:].argmax() + 1
    edge = set(label[0]) | set(label[-1]) | set(label[:, 0]) | set(label[:, -1])
    return np.where(np.isin(label, list(edge - {0, biggest})), 0, alpha)


class Kind:
    """One sheet for the game: how many palettes, and its pictures in the order the program counts them."""
    def __init__(self, palettes):
        self.palettes, self.names, self.pictures = palettes, [], []

    def add(self, name, colour, solid, ax, ay):
        self.names.append(name)
        self.pictures.append((colour, solid, int(round(ax)), int(round(ay))))

    def cut(self, name, source, box, factor, anchor="feet", turn=0, shift=(0, 0)):
        """box: x0, y0, x1, y1 of the sheet. anchor: feet = middle of the lower edge; middle; or a point of the sheet."""
        colour, alpha = source
        x0, y0, x1, y1 = box
        part_c, part_a = colour[y0:y1, x0:x1], alpha[y0:y1, x0:x1]
        part_a = alone(part_a)
        ys, xs = np.nonzero(part_a > 0.5)
        top, left = ys.min(), xs.min()
        part_c, part_a = part_c[top:ys.max() + 1, left:xs.max() + 1], part_a[top:ys.max() + 1, left:xs.max() + 1]
        h, w = part_a.shape
        c, s = shrink(part_c, part_a, factor, turn)
        if turn:
            assert anchor == "middle"
        if anchor == "feet":
            ax, ay = c.shape[1] / 2, c.shape[0]
        elif anchor == "middle":
            ax, ay = c.shape[1] / 2, c.shape[0] / 2
        else:
            ax, ay = (anchor[0] - x0 - left) * factor, (anchor[1] - y0 - top) * factor
        self.add(name, c, s, ax + shift[0], ay + shift[1])


def finish(kinds):
    """Tiles, palettes and parts of every picture; kept in build/dubai while nothing changes."""
    from convert import quantize
    out = {}
    for name, kind in kinds.items():
        key = hashlib.sha256(b"3" + (HERE / "convert.py").read_bytes() + pickle.dumps((kind.palettes, kind.names, kind.pictures))).hexdigest()
        keep = OUT / f"cast-{name}.pickle"
        if keep.exists():
            data = pickle.loads(keep.read_bytes())
            if data["key"] == key:
                out[name] = data
                continue
        print(f"colours of {name} ...", flush=True)
        cells, places = [], []
        for colour, solid, ax, ay in kind.pictures:
            h, w = solid.shape
            columns, rows = -(-w // 16), -(-h // 16)
            c, s = np.zeros((rows * 16, columns * 16, 3), np.float32), np.zeros((rows * 16, columns * 16), bool)
            c[rows * 16 - h:, :w], s[rows * 16 - h:, :w] = colour, solid                 # the lower edge on the grid
            places.append((len(cells), columns, rows, ax, ay + rows * 16 - h))
            for x in range(columns):
                for y in range(rows):
                    cells.append((c[y * 16:y * 16 + 16, x * 16:x * 16 + 16], s[y * 16:y * 16 + 16, x * 16:x * 16 + 16]))
        tall_c, tall_s = np.concatenate([c for c, s in cells]), np.concatenate([s for c, s in cells])
        numbers, chosen, palettes, error = quantize([tall_c], tall_s, kind.palettes, dither=0.0)
        out[name] = dict(key=key, places=places, numbers=numbers[:, 0], chosen=chosen, palettes=palettes, names=kind.names)
        print(f"  {len(kind.names)} pictures, {len(cells)} cells, colour error {error:.4f}", flush=True)
        keep.write_bytes(pickle.dumps(out[name]))
    return out


def blocks(grid):
    """Rectangles that cover the used cells of a grid (columns x rows): neighbours with the same rows go together."""
    runs = []
    for x, column in enumerate(grid):
        used = np.flatnonzero(column)
        if len(used):
            runs.append([x, 1, int(used[0]), int(used[-1]) + 1])
    out = []
    for run in runs:
        last = out[-1] if out else None
        if last and last[0] + last[1] == run[0] and abs(last[2] - run[2]) + abs(last[3] - run[3]) <= 1 and last[1] < 32:
            last[1], last[2], last[3] = last[1] + 1, min(last[2], run[2]), max(last[3], run[3])
        else:
            out.append(run)
    return out


def write(patch, bank, p1, p2, sprites, kinds):
    """The directory: magic, number of sheets, then a long for each. A sheet: palettes, pictures, address of the first palette, and a long
    for every picture: its parts, each a word (palette, or FFFF at the end) and the long address of its sprite."""
    data = finish(kinds)
    blank = bank.next
    bank.data[blank] = np.zeros(256, np.uint8)
    bank.next += 1
    before, bytes_before = bank.next, sum(b - a for a, b in sprites.blocks)
    colours = lambda p: struct.pack(">16H", 0x8000, *((int(r) << 10 | int(g) << 5 | int(b)) for r, g, b in p))
    table = []
    for name in KINDS:
        if name not in data:
            table.append(0)
            continue
        d = data[name]
        at = p2.take(32 * (len(d["palettes"]) + 1), 32)
        white = [[min(31, 20 + int(v) * 11 // 31) for v in c] for c in d["palettes"][0]]      # what flashes when it is hit
        patch.put(at, b"".join(colours(p) for p in d["palettes"]) + colours(white))
        records = []
        for first, columns, rows, ax, ay in d["places"]:
            parts = b""
            for palette in range(len(d["palettes"])):
                grid = np.zeros((columns, rows), bool)
                for x in range(columns):
                    for y in range(rows):
                        i = first + x * rows + y
                        grid[x, y] = d["chosen"][i] == palette and d["numbers"][i].any()
                pieces = blocks(grid)
                if not pieces:
                    continue
                sprite = struct.pack(">BB", len(pieces), 0x30)
                for x, wide, y0, y1 in pieces:
                    sprite += struct.pack(">hhBB", x * 16 - ax, ay - y0 * 16, wide, y1 - y0)
                    for cx in range(x, x + wide):
                        for y in range(y0, y1):
                            i = first + cx * rows + y
                            code = bank.add([d["numbers"][i]])[0] if grid[cx, y] else blank
                            sprite += struct.pack(">H", (code or blank) & 0xFFFF)
                sprite_at = sprites.take(len(sprite), 2)
                patch.put(sprite_at, sprite)
                parts += struct.pack(">HI", palette, sprite_at)
            parts += struct.pack(">H", 0xFFFF)
            here = p1.take(len(parts), 2)
            patch.put(here, parts)
            records.append(here)
        head = struct.pack(">HHI", len(d["palettes"]), len(records), at) + struct.pack(f">{len(records)}I", *records)
        here = p1.take(len(head), 4)
        patch.put(here, head)
        table.append(here)
    sheets = len(table)
    for data in BOXES.values():
        here = p1.take(len(data), 2)
        patch.put(here, data)
        table.append(here)
    assert DIRECTORY + 8 + 4 * len(table) <= HANDLERS
    patch.put(DIRECTORY, struct.pack(f">II{len(table)}I", MAGIC, sheets, *table))
    print(f"cast: {bank.next - before} tiles, {bytes_before - sum(b - a for a, b in sprites.blocks)} bytes of sprites")


def header(kinds):
    """The numbers of the pictures, for the program."""
    lines = ["// Made by tools/dubai/cast.py: the pictures of every sheet, in their order.", "#pragma once", "", "namespace mslug2::recomp::dubai {"]
    for i, name in enumerate(KINDS):
        lines.append(f"namespace {name} {{")
        lines.append(f"inline constexpr unsigned sheet = {i};")
        if name in kinds:
            lines.append("enum Picture : unsigned { " + ", ".join(kinds[name].names) + " };")
        lines.append("}")
    lines += ["// tools/dubai/boxes.py", "namespace box { enum Box : unsigned { " + ", ".join(BOXES) + " }; }"]
    lines += ["}  // namespace mslug2::recomp::dubai", ""]
    target = HERE.parents[1] / "src/recomp/dubai_pictures.h"
    text = "\n".join(lines)
    if not target.exists() or target.read_text() != text:
        target.write_text(text, newline="\n")
        print("changed:", target)


def show(kinds):
    data = finish(kinds)
    strips = []
    for name, d in data.items():
        table = np.array([[(60, 70, 90)] + [tuple(int(v) * 255 // 31 for v in c) for c in p] for p in d["palettes"]], np.uint8)
        row, width = [], 0
        for first, columns, rows, ax, ay in d["places"]:
            picture = np.zeros((rows * 16, columns * 16, 3), np.uint8)
            for x in range(columns):
                for y in range(rows):
                    i = first + x * rows + y
                    picture[y * 16:y * 16 + 16, x * 16:x * 16 + 16] = table[d["chosen"][i]][d["numbers"][i]].reshape(16, 16, 3)
            if 0 <= ay < rows * 16 and 0 <= ax < columns * 16:
                picture[ay, ax] = (255, 0, 0)
            if width + columns * 16 + 8 > 1000:
                strips.append(row)
                row, width = [], 0
            row.append(picture)
            width += columns * 16 + 8
        strips.append(row)
    height = sum(max(p.shape[0] for p in row) + 8 for row in strips)
    canvas = np.full((height, 1008, 3), 40, np.uint8)
    y = 4
    for row in strips:
        x, tall = 4, max(p.shape[0] for p in row)
        for p in row:
            canvas[y + tall - p.shape[0]:y + tall, x:x + p.shape[1]] = p
            x += p.shape[1] + 8
        y += tall + 8
    Image.fromarray(canvas).save(OUT / "cast.png")
    print(OUT / "cast.png", canvas.shape)


def boxes(name, least=400):
    """Where the figures of a sheet are: for whoever writes sheets.py."""
    _, alpha = sheet(name)
    small = np.asarray(Image.fromarray(((alpha > 0.5) * 255).astype(np.uint8)).filter(ImageFilter.MaxFilter(5))) > 0
    label, n, out = np.zeros(small.shape, int), 0, []
    for y0, x0 in zip(*np.nonzero(small)):
        if label[y0, x0]:
            continue
        n += 1
        stack, xs, ys, count = [(y0, x0)], [x0, x0], [y0, y0], 0
        label[y0, x0] = n
        while stack:
            y, x = stack.pop()
            count += 1
            xs, ys = [min(xs[0], x), max(xs[1], x)], [min(ys[0], y), max(ys[1], y)]
            for v, u in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                if 0 <= v < small.shape[0] and 0 <= u < small.shape[1] and small[v, u] and not label[v, u]:
                    label[v, u] = n
                    stack.append((v, u))
        if count >= least:
            out.append((int(xs[0]), int(ys[0]), int(xs[1]) + 1, int(ys[1]) + 1))
    return out


if __name__ == "__main__":
    if len(sys.argv) > 1:
        for argument in sys.argv[1:]:
            print(argument, *boxes(argument), sep="\n  ")
    else:
        import sheets
        header(sheets.KINDS)
        show(sheets.KINDS)
