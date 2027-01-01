"""Mission 2, first part: the beach of Dubai Marina, late in the morning, and the foot of the giant wheel."""
import art
import numpy as np
from kit2 import *
from paint import Scene
from PIL import Image
from scipy import ndimage

NAME, WIDTH = "beach", 2560
KEY = dict(key="#fff8e0", ambient="#80a4b8", shadow=0.5, bloom=0.4, edge=0.32)


def headland():
    """Houses of the first picture on a strip of sand, cut free of their sky: they stand where the two pictures meet, whose horizons differ."""
    p = np.asarray(Image.open(art.HERE / "beach-1.png").convert("RGB"), np.float32)[60:298, 190:352] / 255
    r, g, b = p[..., 0], p[..., 1], p[..., 2]
    cover = 1 - ((b - r > 0.4) & (b > 0.62)).astype(np.float32)
    cover[216:] = 1
    parts, _ = ndimage.label(cover > 0)
    cover = (parts == parts[224, 80]).astype(np.float32)
    x = np.arange(p.shape[1])
    ends = np.clip(np.minimum(x, p.shape[1] - 1 - x) / 14, 0, 1)
    cover[216:] *= (np.arange(22)[:, None] < 8 + 14 * ends[None])
    size = (round(p.shape[1] * 0.6), round(p.shape[0] * 0.6))
    small = lambda a: np.asarray(Image.fromarray(a, "F").resize(size, Image.BOX))
    a = small(cover)
    c = np.stack([small(p[..., i] * cover) for i in range(3)], 2) / np.maximum(a, 0.02)[..., None]
    return c, a > 0.5


def far():
    s = art.far(NAME, [291, 289], scale=0.6)
    ring = next(n for n in range(800, 1600, 16) if np.array_equal(s[:, :300], s[:, n:n + 300]))
    c, a = headland()
    for x in range(588, s.shape[1] - c.shape[1], ring):
        y = 200 - c.shape[0]
        s[y:200, x:x + c.shape[1]][a] = c[a]
    return s


def main():
    s = Scene(WIDTH, 288, 133)
    # 0-520 the beach club
    parasol(s, 40, WALL + 8, ("#28a8a8", "#f8ecd8")); parasol(s, 110, WALL + 12)
    x = art.stand(s, "beach club", 170, WALL + 3, 0.92)
    sign(s, 262, 96, "شاطئ جميرا", 13, light="#ffffff", back="#1c7484", second="JBR BEACH", second_light="#ffe080", anchor="m", depth=20, frame="#60e8ff")
    art.stand(s, "lifeguard", x + 20, WALL + 3, 0.9)
    # 560-1080 surf shop, truck and a wrecked flying boat
    x = art.stand(s, "surf shop", 570, WALL + 3, 0.95)
    x = art.stand(s, "food truck", x + 14, WALL + 4, 0.8)
    art.stand(s, "speedboat", x + 10, WALL + 6, 0.95)
    slab(s, 580, 144, 160, "#c89858", 6)
    slab(s, 772, 128, 130, "#d8ccb8", 6, glow="#ffb060")
    palms(s, [(552, 120, 12), (1096, 112, -12)])
    # 1100-1560 the water park and the hotel
    x = art.stand(s, "slide", 1130, WALL + 3, 0.92)
    x = art.stand(s, "beach hotel", x + 6, WALL + 3, 0.86)
    slab(s, 1130, 104, 110, "#8c6c4c", 6, rail="#c8a878"); slab(s, 1310, 152, 170, "#f0e4d0", glow="#60e8ff"); slab(s, 1316, 112, 150, "#f0e4d0", glow="#60e8ff", rail="#fff8ec")
    parasol(s, 1520, WALL + 10); parasol(s, 1580, WALL + 8, ("#28a8a8", "#f8ecd8"))
    # 1600-2020 the fort on the sand
    sandbags(s, 1624, WALL + 14, 5, 3)
    x = art.stand(s, "beach fort", 1650, WALL + 4, 0.95)
    art.stand(s, "lifeguard", x + 14, WALL + 3, 0.9, mirror=True)
    slab(s, 1700, 152, 130, "#8c8470", rail="#a89870"); holes(s, 1660, 130, 1850, 200, 10)
    crate(s, 1868, WALL + 14, 24, "#8c7c50"); drum(s, 1990, WALL + 12, "#d0a030")
    # 2020-2560 the foot of the giant wheel
    x = art.stand(s, "monorail", 2030, WALL + 4, 0.8)
    art.stand(s, "wheel", x - 4, WALL + 4, 1.0)
    slab(s, 2040, 144, 170, "#d8d8d4", glow="#60e8ff")
    palms(s, [(2540, 116, -10)])
    sand(s, 0, WIDTH, "#f0d49c", "#c09058", tracks=False)
    boardwalk(s, 2016, WIDTH, "#c8b498")
    rubble(s, 2014, WALL + 30, 50, 30, ("#d8c090", "#b89868", "#e8d8b0"))
    for x in range(20, 2000, 150):                       # towels, shells and foot marks
        if s.rng.random() < 0.7:
            at, y = x + between(s, 0, 70), between(s, 240, 256)
            c = pick(s, "#e86050", "#28a8a8", "#f0c040", "#f0f0e8")
            s.poly([(at, y), (at + 34, y), (at + 28, y + 6), (at - 6, y + 6)], c, 6); s.poly([(at + 10, y), (at + 15, y), (at + 9, y + 6), (at + 4, y + 6)], mix(c, "#ffffff", 0.6), 6)
    for i in range(110):
        x, y = between(s, 0, 2010), between(s, 216, 284)
        s.ellipse(x, y, between(s, 1, 2.6), between(s, 0.8, 1.6), pick(s, "#fff8e8", "#c8a070", "#f0b8a0"), 20)
    soot(s, 1010, 238, 80, 22, 0.45); soot(s, 1760, 240, 90, 22, 0.4); soot(s, 2280, 236, 80, 20, 0.35)
    return s


PLATFORMS = [(580, 740, 144), (772, 902, 128), (1130, 1240, 104), (1310, 1480, 152), (1316, 1466, 112), (1700, 1830, 152), (2040, 2210, 144)]
