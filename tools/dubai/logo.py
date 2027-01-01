"""The first logo, "0xdonnie", for MSlug2 --logo: 120 pictures of 320 x 224, twelve in a row, four seconds.

    python tools/dubai/logo.py OUT.png

The letters fly in one after the other like stamped metal, sparks jump, a light runs over them, and they fade to black.
"""
import sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H, FRAMES = 320, 224, 120
TEXT = "0xdonnie"
SIZE, BIG = 69, 8
RAMP = np.array([(255, 250, 200), (255, 226, 110), (255, 184, 40), (246, 128, 16), (206, 72, 8), (140, 32, 8)], float)
STEEL = np.array([(96, 40, 24), (60, 20, 16)], float)


def shrink(mask):
    h, w = mask.shape
    return mask.reshape(h // BIG, BIG, w // BIG, BIG).mean((1, 3))


def letters():
    """Every letter as (x, y, colours, cover), drawn large and made small, so that the edges are clean pixels."""
    font = ImageFont.truetype("C:/Windows/Fonts/impact.ttf", SIZE * BIG)
    gap = 3 * BIG
    widths = [font.getbbox(c)[2] - font.getbbox(c)[0] for c in TEXT]
    total = sum(widths) + gap * (len(TEXT) - 1)
    x = (W * BIG - total) // 2
    out = []
    for c, width in zip(TEXT, widths):
        big = Image.new("L", (W * BIG, H * BIG))
        ImageDraw.Draw(big).text((x - font.getbbox(c)[0], 68 * BIG), c, 255, font)
        out.append(shrink(np.asarray(big, float) / 255) > 0.5)
        x += width + gap
    return out


def moved(mask, dx, dy):
    return np.roll(np.roll(mask, dy, 0), dx, 1)


def grown(mask):
    out = mask.copy()
    for dx in (-1, 0, 1):
        for dy in (-1, 0, 1):
            out |= moved(mask, dx, dy)
    return out


def metal(mask, top, bottom):
    """Colours and cover of a letter with its depth and black rim."""
    picture = np.zeros((H, W, 3))
    depth = np.zeros_like(mask)
    for k in range(1, 6):
        depth |= moved(mask, -k, k)
    rows = np.clip((np.arange(H) - top) / max(1, bottom - top), 0, 0.999)
    step = (rows * len(RAMP)).astype(int)
    picture[depth] = STEEL[1]
    near = depth & ~moved(mask, -5, 5) & moved(mask, -1, 1)
    picture[near] = STEEL[0]
    picture[mask] = np.broadcast_to(RAMP[step][:, None], picture.shape)[mask]
    picture[mask & ~moved(mask, 1, 1)] = (255, 255, 236)          # light from the upper left
    picture[mask & ~moved(mask, -1, -1)] = (120, 28, 8)
    rim = grown(grown(mask | depth))
    return picture, rim


def enlarged(picture, cover, factor, centre):
    """A letter as it comes towards the screen."""
    cy, cx = centre
    y = np.clip(((np.arange(H) - cy) / factor + cy).round().astype(int), 0, H - 1)
    x = np.clip(((np.arange(W) - cx) / factor + cx).round().astype(int), 0, W - 1)
    return picture[y][:, x], cover[y][:, x]


def main(target):
    rng = np.random.default_rng(8)
    masks = letters()
    rows = np.flatnonzero(np.any(masks, 0).any(1))
    top, bottom = rows[0], rows[-1]
    made = [metal(m, top, bottom) for m in masks]
    centres = [tuple(int(a.mean()) for a in np.nonzero(m)) for m in masks]
    allm = np.any(masks, 0)
    LAND = [8 + 5 * i for i in range(len(TEXT))]
    sparks = []
    for land, (cy, cx) in zip(LAND, centres):
        for _ in range(16):
            sparks.append((land, cx + rng.uniform(-12, 12), bottom + 2, rng.uniform(-3.2, 3.2), rng.uniform(-5.5, -1.0), rng.integers(7, 15)))
    frames = np.zeros((FRAMES, H, W, 3), np.uint8)
    for t in range(FRAMES):
        p = np.zeros((H, W, 3))
        glow = np.exp(-((np.arange(H) - (top + bottom) / 2) / 46.0) ** 2)[:, None] * np.exp(-((np.arange(W) - W / 2) / 130.0) ** 2)
        strength = np.clip((t - 6) / 40, 0, 1)
        bands = np.floor(glow * 7) / 7 * strength
        p += bands[..., None] * (64, 18, 6)
        for (picture, cover), centre, land in zip(made, centres, LAND):
            if t < land - 5:
                continue
            factor = 1 + 0.9 * max(0, land - t)
            a, c = (picture, cover) if factor == 1 else enlarged(picture, cover, factor, centre)
            p[c] = a[c]
            if 0 <= t - land < 2:
                p[c & (a.sum(2) > 200)] = (255, 255, 255)
        at = (t - 62) * 9 - 30                                  # the light that runs over the finished word
        if t >= 62:
            yy, xx = np.mgrid[0:H, 0:W]
            along = xx + (yy - top) * 0.5 - at
            p[allm & (along > 0) & (along < 16)] = (255, 255, 255)
            p[allm & (along > 20) & (along < 24)] = (255, 250, 200)
        for land, x, y, vx, vy, life in sparks:
            age = t - land
            if 0 <= age < life:
                px, py = int(x + vx * age), int(y + vy * age + 0.35 * age * age)
                if 1 <= px < W - 2 and 1 <= py < H - 2:
                    p[py:py + 2, px:px + 2] = (255, 255, 210) if age < life * 0.4 else (255, 170, 30) if age < life * 0.75 else (190, 60, 10)
        shake = [(0, 2), (0, -1)]
        for land in LAND:
            if 0 <= t - land < 2:
                p = np.roll(p, shake[t - land][1], 0)
        fade = np.clip((FRAMES - 2 - t) / 12, 0, 1)
        fade = np.floor(fade * 6) / 6
        frames[t] = (np.clip(p * fade, 0, 255) / 255 * 31).round() * 255 / 31     # the machine's 32 steps
    sheet = Image.fromarray(frames.reshape(FRAMES // 12, 12, H, W, 3).transpose(0, 2, 1, 3, 4).reshape(FRAMES // 12 * H, 12 * W, 3))
    sheet = sheet.quantize(256, method=Image.MEDIANCUT, dither=Image.Dither.NONE)
    sheet.save(target, optimize=True)


main(sys.argv[1])
