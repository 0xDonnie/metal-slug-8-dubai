"""Far pictures painted by an image generator, for the maps that have some in tools/dubai/art: <name>-1.png, <name>-2.png, from left to right.

They are about 1086 x 362. Every picture is cut free of its rounded corners, made as small as the distance asks for, laid with its
horizon on the line of the map's own horizon and joined to the next over a few columns. The row of pictures repeats itself, always
after a whole number of tiles, so that the second time costs no room.
"""
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage

HERE = Path(__file__).resolve().parent / "art"


def pictures(name):
    return sorted(HERE.glob(f"{name}-[0-9].png"))


def stitch(a, b):
    """a goes over into b along the line from top to bottom where the two differ least."""
    cost = ((a - b) ** 2).sum(2)
    way = cost.copy()
    for r in range(1, len(way)):
        near = np.stack([np.concatenate([[9e9], way[r - 1, :-1]]), way[r - 1], np.concatenate([way[r - 1, 1:], [9e9]])])
        way[r] += near.min(0)
    out = b.copy()
    c = int(way[-1].argmin())
    for r in range(len(way) - 1, -1, -1):
        if r < len(way) - 1:
            lo = max(0, c - 1)
            c = lo + int(way[r, lo:c + 2].argmin())
        out[r, :c] = a[r, :c]
    return out


def even(a, b, wide=280, edge=70):
    """Two pictures side by side get the same tint where they meet: half the difference each, less and less with distance."""
    def tint(part):
        return ndimage.gaussian_filter1d(np.median(part, 1), 14, axis=0)
    apart = (tint(b[:, :edge]) - tint(a[:, -edge:]))[:, None] / 2
    fade = np.clip(1 - np.arange(wide) / wide, 0, 1)[None, :, None]
    fade = fade * fade * (3 - 2 * fade)
    a[:, -wide:] += apart * fade[:, ::-1]
    b[:, :wide] -= apart * fade


def far(name, horizon, base=196, scale=0.44, width=2240, height=288, join=48, sharpen=0.35, light=1.0, sun=None, same=False):
    """sun: (picture, column of it, how far it shines): what is mirrored above a picture must not show a second one.
    same: brings the tints of neighbours together.
    horizon: the row of the pictures that comes to lie on row `base`; one number, or one for each picture."""
    strips = []
    files = pictures(name)
    for i, path in enumerate(files):
        p = Image.open(path).convert("RGB")
        p = p.crop((6, 0, p.width - 7, p.height))
        w = round(p.width * scale)
        if i == len(files) - 1:                                 # the whole row is a number of tiles long
            total = sum(s.shape[1] - join for s in strips) + w - join
            w -= total % 16
        small = np.asarray(p.resize((w, round(p.height * scale)), Image.BOX), np.float32) / 255
        soft = np.asarray(p.resize((w // 2, round(p.height * scale) // 2), Image.BOX).resize((w, small.shape[0]), Image.BILINEAR), np.float32) / 255
        small = np.clip(small + (small - soft) * sharpen, 0, 1)
        at = round((horizon if isinstance(horizon, int) else horizon[i]) * scale)
        rows = np.arange(height) - base + at
        first, last = round(3 * scale) + 1, small.shape[0] - round(14 * scale) - 1
        rows = np.where(rows < first, 2 * first - rows, rows)            # above it the sky is its mirror image, below it the last row goes on
        rows = np.clip(rows, 0, last)
        strip = small[rows]
        if sun is not None and sun[0] == i:
            plain = ndimage.gaussian_filter1d(strip[base - at + first], 40, axis=0, mode="nearest")
            near = np.clip(1.6 - np.abs(np.arange(w) - sun[1]) / sun[2], 0, 1)[None, :, None]
            above = strip[:base - at + first]
            above[:] = above * (1 - near) + plain[None] * near
        strips.append(strip)
    if same:
        for i, s in enumerate(strips):
            even(strips[i - 1], s)
    ring = []
    for i, s in enumerate(strips):
        before = strips[i - 1][:, -join:]
        ring.append(np.concatenate([stitch(before, s[:, :join]), s[:, join:-join]], 1))
    ring = np.concatenate(ring, 1)
    assert ring.shape[1] % 16 == 0, ring.shape
    times = width // ring.shape[1] + 1
    return np.clip(np.tile(ring, (1, times, 1))[:, :width] * light, 0, 1)


def front(name, x0=0, x1=None, scale=0.5, ground=346, mirror=False, sharpen=0.35, light=1.0, grade=None, without=()):
    """Buildings cut out of a picture <name>.png with a magenta background: columns x0 to x1, standing on its row `ground`.

    Gives (colours, cover) for Scene.paste."""
    p = np.array(Image.open(HERE / f"{name}.png").convert("RGB"), np.float32) / 255
    if without:                                                     # what belongs to a neighbour
        gone = Image.new("L", (p.shape[1], p.shape[0]))
        for points in without:
            ImageDraw.Draw(gone).polygon(points, fill=255)
        p[np.asarray(gone) > 0] = (1, 0, 1)
    p = p[4:ground, x0:x1]
    r, g, b = p[..., 0], p[..., 1], p[..., 2]
    much = np.minimum(r, b) - g                                     # how magenta a pixel is
    cover = 1 - np.clip((much - 0.3) / 0.35, 0, 1) * np.clip(1.6 - np.abs(r - b) / 0.14, 0, 1) * np.clip((np.minimum(r, b) - 0.5) / 0.2, 0, 1)
    spill = np.clip(much - 0.12, 0, 1) * (np.abs(r - b) < 0.3) * (cover < 1)
    p = np.stack([r - spill, g, b - spill], 2)
    w, h = round(p.shape[1] * scale), round(p.shape[0] * scale)

    def small(a, w, h):
        return np.asarray(Image.fromarray(a.astype(np.float32), "F").resize((w, h), Image.BOX))
    a = small(cover, w, h)
    c = np.stack([small(p[..., i] * cover, w, h) for i in range(3)], 2) / np.maximum(a, 0.02)[..., None]
    soft = np.stack([np.asarray(Image.fromarray(c[..., i]).resize((w // 2, h // 2), Image.BOX).resize((w, h), Image.BILINEAR)) for i in range(3)], 2)
    edge = (a > 0.98)[..., None]
    c = np.clip(c + (c - soft) * sharpen * edge, 0, 1) * light
    if grade is not None:
        c = np.clip(c * np.asarray(grade, np.float32), 0, 1)
    a = np.where(a > 0.5, 1.0, 0.0).astype(np.float32)
    parts, count = ndimage.label(a > 0, np.ones((3, 3)))            # crumbs of the neighbours, at the edges of the cut
    for number, place in enumerate(ndimage.find_objects(parts), 1):
        if (place[0].start == 0 or place[1].start == 0 or place[1].stop == a.shape[1]) and (parts == number).sum() < 600 * (scale / 0.5) ** 2:
            a[parts == number] = 0
    return (c[:, ::-1], a[:, ::-1]) if mirror else (c.astype(np.float32), a)


# Buildings in the pictures: picture, first and last column, the row they stand on.
PIECES = {
    "mall": ("downtown-front-1", 4, 366, 346), "cafe": ("downtown-front-1", 366, 546, 346), "lobby": ("downtown-front-1", 542, 858, 346),
    "souk": ("downtown-front-1", 852, 1084, 346), "metro": ("downtown-front-2", 4, 313, 346, [(314, 171), (301, 174), (299, 198), (289, 198), (289, 246), (299, 246), (299, 350), (314, 350)]), "robots": ("downtown-front-2", 290, 568, 346, [(280, 130), (314, 130), (314, 166), (299, 172), (290, 192), (280, 192)], [(280, 245), (299, 245), (299, 350), (280, 350)]),
    "site": ("downtown-front-2", 564, 892, 346), "post": ("downtown-front-2", 882, 1083, 346), "tower": ("downtown-front-3", 5, 1083, 349),
    "club": ("marina-front-1", 5, 304, 347), "fish": ("marina-front-1", 268, 536, 347), "flats": ("marina-front-1", 503, 803, 347),
    "boats": ("marina-front-1", 793, 1080, 347), "yacht": ("marina-front-2", 4, 436, 345), "taxi": ("marina-front-2", 418, 753, 345),
    "liner": ("marina-front-3", 5, 1082, 350),
    "command": ("marina-front-2", 740, 1082, 345),
    "office": ("jlt-front-1", 5, 290, 321), "shawarma": ("jlt-front-1", 262, 482, 321), "screens": ("jlt-front-1", 456, 670, 321),
    "garage": ("jlt-front-1", 654, 908, 321), "arcade": ("jlt-front-1", 904, 1081, 321),
    "tram": ("jlt-front-2", 4, 296, 347), "walkway": ("jlt-front-2", 238, 592, 347), "radar": ("jlt-front-2", 588, 852, 347), "glass": ("jlt-front-2", 844, 1081, 347),
    "fort": ("desert-front-2", 3, 197, 343), "tents": ("desert-front-2", 196, 520, 343, [(302, 0), (302, 150), (325, 172), (350, 187), (400, 203), (440, 209), (447, 240), (530, 240), (530, 0)]), "depot": ("desert-front-2", 516, 884, 343, [(500, 0), (642, 0), (642, 224), (590, 234), (560, 226), (500, 236)]), "solar": ("desert-front-2", 880, 1082, 343),
    "castle": ("desert-front-1", 3, 262, 342), "wreck": ("desert-front-1", 122, 660, 342, [(110, 0), (110, 290), (150, 236), (176, 236), (236, 208), (254, 212), (244, 180), (262, 165), (262, 0)], [(606, 212), (596, 292), (550, 292), (550, 345), (665, 345), (665, 200), (640, 200)]), "store": ("desert-front-1", 552, 1083, 342, [(540, 0), (650, 0), (650, 128), (636, 200), (606, 236), (600, 290), (540, 292)]), "mirrors": ("desert-front-1", 858, 1083, 342),
    "warehouse": ("alquoz-front-1", 5, 328, 345), "gallery": ("alquoz-front-1", 326, 572, 345), "repair": ("alquoz-front-1", 570, 854, 345), "junk": ("alquoz-front-1", 853, 1083, 345),
    "boxes": ("alquoz-front-2", 5, 256, 345), "tea": ("alquoz-front-2", 246, 440, 345), "foundry": ("alquoz-front-2", 404, 756, 345), "hangar": ("alquoz-front-2", 740, 1083, 345),
    "villa": ("jumeirah-front-1", 5, 298, 346), "mosque": ("jumeirah-front-1", 296, 506, 346), "shops": ("jumeirah-front-1", 503, 812, 346), "beach": ("jumeirah-front-1", 810, 1083, 344),
    "camp": ("jumeirah-front-2", 5, 432, 347), "ice": ("jumeirah-front-2", 378, 584, 347, [(370, 0), (440, 0), (440, 188), (394, 204), (370, 215)], [(530, 0), (600, 0), (600, 172), (560, 172), (530, 180)]), "terrace": ("jumeirah-front-2", 536, 878, 347, [(530, 205), (584, 205), (584, 350), (530, 350)]), "gate": ("jumeirah-front-2", 864, 1083, 347, [(860, 0), (893, 0), (893, 200), (860, 210)]),
    "cabin": ("helipad-front-1", 5, 358, 331, [(232, 0), (358, 0), (358, 166), (312, 166), (312, 156), (232, 156)]),
    "cabin broken": ("helipad-front-1", 366, 720, 331, [(628, 0), (720, 0), (720, 134), (628, 134)]), "cabin ruin": ("helipad-front-1", 728, 1080, 331),
    "lift": ("burj-front-3", 240, 850, 338), "sail": ("burj-front-1", 5, 1082, 348), "atrium": ("burj-front-2", 6, 1081, 352),
    # the new zones of Missions 2 to 5
    "beach club": ("beach-front-1", 3, 254, 304), "surf shop": ("beach-front-1", 256, 444, 304), "lifeguard": ("beach-front-1", 445, 584, 304),
    "slide": ("beach-front-1", 585, 758, 304), "wheel": ("beach-front-1", 758, 1052, 304),
    "food truck": ("beach-front-2", 2, 215, 295), "beach hotel": ("beach-front-2", 215, 437, 295), "speedboat": ("beach-front-2", 438, 601, 295),
    "beach fort": ("beach-front-2", 602, 815, 295), "monorail": ("beach-front-2", 815, 1053, 295),
    "steel gate": ("factory-front-1", 2, 230, 311), "cabins": ("factory-front-1", 231, 463, 311), "robot arm": ("factory-front-1", 464, 659, 311),
    "press": ("factory-front-1", 660, 852, 311), "control room": ("factory-front-1", 855, 1053, 311),
    "rack": ("factory-front-2", 3, 253, 303), "furnace": ("factory-front-2", 254, 454, 303), "test chamber": ("factory-front-2", 456, 624, 303, [(618, 100), (626, 100), (626, 240), (618, 240)]),
    "forklift": ("factory-front-2", 620, 820, 303, [(618, 240), (627, 240), (627, 303), (618, 303)]), "fan": ("factory-front-2", 825, 1053, 303),
    "ticket gates": ("metro-front-1", 4, 240, 284), "vending": ("metro-front-1", 242, 433, 284),
    "escalator": ("metro-front-1", 432, 703, 284, [(669, 184), (705, 176), (705, 290), (669, 290)]),
    "carriage": ("metro-front-1", 668, 1053, 284, [(660, 0), (706, 0), (706, 172), (670, 186), (660, 186)]),
    "glass lift": ("metro-front-2", 7, 170, 292), "station cafe": ("metro-front-2", 171, 357, 292), "barricade": ("metro-front-2", 358, 579, 292),
    "clock arch": ("metro-front-2", 578, 863, 292), "track wagon": ("metro-front-2", 864, 1049, 292),
    "temple gate": ("ruins-front-1", 2, 225, 288), "pillars": ("ruins-front-1", 226, 416, 288),
    "falcon head": ("ruins-front-1", 416, 609, 288, [(594, 110), (612, 110), (612, 150), (594, 150)]),
    "dig": ("ruins-front-1", 594, 853, 288, [(590, 150), (609, 150), (609, 292), (590, 292)], [(838, 190), (853, 190), (853, 292), (838, 292)]),
    "dome": ("ruins-front-1", 839, 1053, 288, [(836, 100), (853, 100), (853, 190), (836, 190)]),
    "city wall": ("ruins-front-2", 2, 264, 299), "falcon statue": ("ruins-front-2", 264, 437, 299, [(422, 130), (440, 130), (440, 210), (422, 210)]),
    "old well": ("ruins-front-2", 424, 648, 299, [(420, 214), (438, 214), (438, 300), (420, 300)]),
    "aircraft": ("ruins-front-2", 647, 921, 299, [(866, 262), (900, 215), (925, 200), (925, 300), (866, 300)]),
    "step tower": ("ruins-front-2", 866, 1055, 299, [(860, 120), (921, 120), (921, 190), (905, 208), (880, 250), (860, 256)]),
}


def stand(s, name, x, base, scale=0.5, mirror=False, depth=0, **more):
    """Puts a building of the pictures into the scene and gives the column where it ends."""
    picture, x0, x1, ground, *without = PIECES[name]
    p = front(picture, x0, x1, scale, ground, mirror, without=without, **more)
    s.paste(p, x, base, depth)
    return int(x) + p[0].shape[1]
