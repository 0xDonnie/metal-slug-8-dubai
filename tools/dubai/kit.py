"""Things that stand in the seven maps. x and y are pixels of the map; FEET is where soldiers walk, WALL where walls meet the ground."""
import math

import numpy as np

from paint import mix, noise, rgb

FEET, WALL = 224, 210


def pick(s, *choices):
    return choices[int(s.rng.integers(len(choices)))]


def between(s, a, b):
    return float(s.rng.uniform(a, b))


# ---------------------------------------------------------------- ground
def ground(s, x0, x1, colour="#8a8078", joint=0.72, tile=48, kerb="#5e5a5a", low="#4a4648", texture="stone", rough=0.16, glow=None, wall=WALL):
    """Paving seen a little from above: joints lie closer together at the back. In front a kerb and the road below it."""
    y = np.arange(wall, 288)
    t = (y - wall) / (264 - wall)
    s.fade(x0, wall, x1 - x0, 264 - wall, mix(colour, "#000000", 0.18), mix(colour, "#ffffff", 0.08), None, texture=texture, amount=rough)
    box = s._box(x0, wall, x1, 288)
    s.depth[box[1]:box[3], box[0]:box[2]] = (2 + (y - wall) * 0.5)[:, None]
    lines = [wall + (264 - wall) * v for v in (0.0, 0.1, 0.25, 0.46, 0.74)]
    for i, a in enumerate(lines):
        b = lines[i + 1] if i + 1 < len(lines) else 264
        s.rect(x0, a, x1 - x0, 1, mix(colour, "#000000", 1 - joint))
        s.rect(x0, a + 1, x1 - x0, 1, mix(colour, "#ffffff", 0.16))
        step = tile * (0.8 + 0.2 * i)
        at = x0 + (step / 2 if i % 2 else 0)
        while at < x1:
            s.rect(at, a, 1, b - a, mix(colour, "#000000", 1 - joint))
            s.rect(at + 1, a + 1, 1, b - a - 1, mix(colour, "#ffffff", 0.12))
            if s.rng.random() < 0.25:
                s.rect(at + 1, a + 1, step - 1, b - a - 1, mix(colour, pick(s, "#000000", "#ffffff"), between(s, 0.04, 0.12)), texture=texture, amount=rough)
            at += step
    s.rect(x0, 264, x1 - x0, 3, mix(kerb, "#ffffff", 0.35), 34, texture="grain", amount=0.2)
    s.fade(x0, 267, x1 - x0, 7, kerb, mix(kerb, "#000000", 0.35), 33, texture="grain", amount=0.25)
    s.fade(x0, 274, x1 - x0, 14, low, mix(low, "#000000", 0.35), 20, texture="stone", amount=0.3)
    at = x0
    while at < x1:
        s.rect(at, 264, 1, 10, mix(kerb, "#000000", 0.5))
        at += 40
    if glow:
        s.rect(x0, 268, x1 - x0, 2, glow, light=glow, glow=0.75)


def sand(s, x0, x1, colour="#d8a868", dark="#a87040", wall=WALL, tracks=True):
    s.fade(x0, wall, x1 - x0, 288 - wall, mix(colour, dark, 0.25), mix(colour, dark, 0.55), None, texture="stone", amount=0.12)
    box = s._box(x0, wall, x1, 288)
    s.depth[box[1]:box[3], box[0]:box[2]] = (2 + (np.arange(box[1], box[3]) - wall) * 0.5)[:, None]
    for i in range(int((x1 - x0) / 7)):          # ripples: a bright back and a dark front
        x, y = between(s, x0, x1), wall + (288 - wall) * s.rng.random() ** 0.8
        n = between(s, 8, 34) * (0.5 + (y - wall) / 60)
        s.line([(x, y), (x + n * 0.3, y - 1.2), (x + n * 0.7, y - 1), (x + n, y + 0.5)], 1, mix(colour, "#fff0c0", 0.45))
        s.line([(x, y + 1.6), (x + n * 0.4, y + 0.8), (x + n, y + 2)], 1.3, mix(colour, dark, 0.75))
    if tracks:
        for y in (240, 254):
            for x in range(int(x0), int(x1), 7):
                if s.rng.random() < 0.8:
                    s.rect(x, y, 4, 2, mix(colour, dark, 0.8))
                    s.rect(x, y + 2, 4, 1, mix(colour, "#fff0c0", 0.4))


def raised(s, x0, x1, height, colour="#8a8078", ramp=(True, True), face="#6a6460", glow=None):
    """A higher piece of ground with ramps of one in four, and what is solid there: list of (column, row, bytes) for the terrain."""
    y = FEET - height
    run = height * 4
    left, right = (run if ramp[0] else 0), (run if ramp[1] else 0)
    s.poly([(x0, WALL + 26), (x0 + left, y - 12), (x1 - right, y - 12), (x1, WALL + 26)], mix(colour, "#ffffff", 0.06), 9, texture="stone", amount=0.14)
    s.poly([(x0, FEET + 14), (x0 + left, y + 14), (x1 - right, y + 14), (x1, FEET + 14), (x1, 265), (x0, 265)], face, 18, texture="stone", amount=0.2)
    s.line([(x0, FEET + 14), (x0 + left, y + 14), (x1 - right, y + 14), (x1, FEET + 14)], 3, mix(colour, "#ffffff", 0.3), 22)
    if glow:
        s.line([(x0, FEET + 18), (x0 + left, y + 18), (x1 - right, y + 18), (x1, FEET + 18)], 1.5, glow, light=glow, glow=0.8)
    for x in range(int(x0) + 20, int(x1) - 10, 36):
        top = y + 18 if x0 + left <= x <= x1 - right else FEET + 18 - (min(x - x0, x1 - x) / 4)
        s.rect(x, top, 1, 265 - top, mix(face, "#000000", 0.45))
        s.rect(x + 1, top, 1, 265 - top, mix(face, "#ffffff", 0.14))


def cracks(s, x0, x1, count, y0=214, y1=260, colour="#2a2628"):
    for _ in range(count):
        x, y = between(s, x0, x1), between(s, y0, y1)
        points = [(x, y)]
        for _ in range(int(s.rng.integers(3, 7))):
            x, y = x + between(s, 3, 9), y + between(s, -3, 3)
            points.append((x, y))
        s.line(points, 1, colour)


def rubble(s, x, y, w, count, colours=("#8a8078", "#6a6460", "#a89c90"), depth=26):
    for _ in range(count):
        u = s.rng.normal(0, 0.28)
        size = between(s, 1.5, 7) * (1 - min(abs(u), 0.8) * 0.6)
        cx, cy = x + u * w, y - max(0, (0.5 - abs(u))) * between(s, 0, w * 0.22)
        n = int(s.rng.integers(4, 7))
        turn = between(s, 0, 6.28)
        s.poly([(cx + math.cos(turn + 6.28 * i / n) * size * between(s, 0.7, 1.2), cy + math.sin(turn + 6.28 * i / n) * size * 0.75) for i in range(n)],
               mix(pick(s, *colours), "#000000", between(s, 0, 0.25)), depth + size, texture="grain", amount=0.3)


# ---------------------------------------------------------------- walls and buildings
def curtain(s, x, y, w, h, glass="#24506e", sky="#7fb4c8", frame="#8c98a4", cell=(24, 32), lit=0.2, warm="#ffc878", depth=0, seed=0, fins=0):
    """A wall of glass: panes with the sky's reflection, some with a room behind them, between metal bars."""
    cw, ch = cell
    s.fade(x, y, w, h, mix(glass, sky, 0.3), glass, depth)
    rng = np.random.default_rng(int(x) * 7 + int(y) + seed)
    band = noise(int(h) + 1, int(w) + 1, 60, int(x) + 11 + seed)
    box = s._box(x, y, x + w, y + h)
    if box is None:
        return
    yy, xx = np.mgrid[box[1]:box[3], box[0]:box[2]]
    streak = np.clip(np.sin((xx + yy * 0.9) / 37 + band[:box[3] - box[1], :box[2] - box[0]] * 5) - 0.35, 0, 1)
    s.colour[box[1]:box[3], box[0]:box[2]] += streak[..., None] * rgb(sky) * 0.34
    across, down = int(math.ceil(w / cw)), int(math.ceil(h / ch))
    rooms = noise(down + 2, across + 2, 2, int(x) * 3 + int(y) + seed)                   # lit rooms lie together
    edge = float(np.quantile(rooms[:down, :across] * 0.55 + 0.225, lit)) if lit < 1 else 9
    for i in range(across):
        for j in range(down):
            px, py = x + i * cw, y + j * ch
            pw, ph = min(cw, x + w - px), min(ch, y + h - py)
            r = rng.random() * 0.45 + 0.55 * float(rooms[min(j, rooms.shape[0] - 1), min(i, rooms.shape[1] - 1)])
            if r < edge:
                c = mix(warm, pick(s, "#ffffff", "#80d0ff", "#ff9050"), rng.random() * 0.4)
                s.fade(px, py, pw, ph, mix(c, glass, 0.35), mix(c, glass, 0.6), light=mix(c, glass, 0.4), glow=0.35)
                s.rect(px + 3, py + 2, pw - 6, 1, "#fff8e0", light="#fff0d0", glow=0.7)
                if rng.random() < 0.45 and pw > 14 and ph > 18:         # somebody, or a plant, against the light
                    fx, tone = px + rng.uniform(4, pw - 11), mix(c, glass, 0.8)
                    tall = min(ph * 0.62, 22)
                    if rng.random() < 0.6:
                        s.ellipse(fx + 3.5, py + ph - tall, 1.9, 2.3, tone, light=mix(tone, "#000000", 0.5))
                        s.poly([(fx + 0.5, py + ph), (fx + 0.2, py + ph - tall + 5), (fx + 2, py + ph - tall + 2.5), (fx + 5, py + ph - tall + 2.5), (fx + 6.8, py + ph - tall + 5), (fx + 6.5, py + ph)], tone, light=mix(tone, "#000000", 0.5))
                    else:
                        for a in range(5):
                            s.line([(fx + 3, py + ph), (fx + 3 + (a - 2) * 2.6, py + ph - tall * (0.8 - abs(a - 2) * 0.13))], 1.3, mix(tone, "#205030", 0.3), light=mix(tone, "#000000", 0.5))
            elif r > 0.72:
                s.rect(px, py, pw, ph, mix(glass, pick(s, "#000000", sky), 0.25))
            s.line([(px + 2, py + ph * 0.6), (px + pw * 0.55, py + 2)], 1, mix(glass, "#ffffff", 0.35))
    at = x
    while at <= x + w + 0.5:
        s.rect(at - 1, y, 2, h, frame, depth + 2 + fins)
        at += cw
    at = y
    while at <= y + h + 0.5:
        s.rect(x, at - 1, w, 2, mix(frame, "#000000", 0.1), depth + 2)
        at += ch


def panels(s, x, y, w, h, colour, depth=4, cell=(40, 28), texture="streaks", amount=0.16, bolts=True, seams=0.45):
    """Metal or concrete plates."""
    cw, ch = cell
    s.rect(x, y, w, h, colour, depth, texture=texture, amount=amount)
    row, py = 0, y
    while py < y + h:
        px = x - (cw / 2 if row % 2 else 0)
        while px < x + w:
            a, b = max(px, x), min(px + cw, x + w)
            if b - a > 2:
                if s.rng.random() < 0.3:
                    s.rect(a, py, b - a, min(ch, y + h - py), mix(colour, pick(s, "#000000", "#ffffff"), between(s, 0.04, 0.14)), texture=texture, amount=amount)
                s.rect(a, py, 1, min(ch, y + h - py), mix(colour, "#000000", seams))
                s.rect(a + 1, py, 1, min(ch, y + h - py), mix(colour, "#ffffff", 0.18))
                if bolts and ch > 12:
                    for bx in (a + 4, b - 4):
                        s.rect(bx, py + 4, 1, 1, mix(colour, "#ffffff", 0.4)); s.rect(bx, py + 5, 1, 1, mix(colour, "#000000", 0.5))
            px += cw
        s.rect(x, py, w, 1, mix(colour, "#000000", seams))
        s.rect(x, py + 1, w, 1, mix(colour, "#ffffff", 0.2))
        py += ch
        row += 1


def bricks(s, x, y, w, h, colour, depth=4, size=(14, 6), amount=0.2):
    s.rect(x, y, w, h, colour, depth, texture="stone", amount=amount)
    bw, bh = size
    row, py = 0, y
    while py < y + h:
        s.rect(x, py, w, 1, mix(colour, "#000000", 0.35))
        px = x - (bw / 2 if row % 2 else 0)
        while px < x + w:
            if px > x:
                s.rect(px, py, 1, min(bh, y + h - py), mix(colour, "#000000", 0.32))
            if s.rng.random() < 0.22:
                a, b = max(px + 1, x), min(px + bw, x + w)
                if b > a:
                    s.rect(a, py + 1, b - a, min(bh - 1, y + h - py - 1), mix(colour, pick(s, "#000000", "#ffffff", "#804020"), between(s, 0.08, 0.2)), texture="grain", amount=0.2)
            px += bw
        py += bh
        row += 1


def cornice(s, x, y, w, colour, depth=14, h=7):
    s.rect(x - 3, y, w + 6, h, colour, depth, texture="grain", amount=0.12)
    s.rect(x - 1, y + h, w + 2, 3, mix(colour, "#000000", 0.25), depth - 5)
    s.rect(x - 3, y, w + 6, 1, mix(colour, "#ffffff", 0.4))


def door(s, x, y, w, h, colour="#3c4854", glow="#40e0ff", depth=2):
    s.rect(x - 4, y - 5, w + 8, h + 5, mix(colour, "#ffffff", 0.3), depth + 6, texture="grain", amount=0.1)
    s.rect(x, y, w, h, colour, depth, texture="streaks", amount=0.2)
    s.rect(x + w / 2 - 0.5, y, 1, h, "#0c1016")
    for a in (x + 3, x + w / 2 + 3):
        s.rect(a, y + 5, w / 2 - 6, h * 0.35, mix(colour, "#000000", 0.3), depth - 1)
        s.rect(a, y + h * 0.55, w / 2 - 6, h * 0.35, mix(colour, "#ffffff", 0.1), depth + 1)
    s.rect(x, y - 3, w, 1.6, glow, light=glow, glow=0.9)
    s.rect(x + w + 1, y + h * 0.45, 2, 4, "#ff4040", light="#ff4040", glow=0.9)


def arch(s, x, y, w, h, colour="#2a2030", depth=-4, rim="#c8a070", light=None):
    """A pointed opening."""
    n = 14
    top = [(x + w * i / n, y + h * 0.42 * (1 - (1 - abs(2 * i / n - 1)) ** 0.62)) for i in range(n + 1)]
    big = [(x - 4 + (w + 8) * i / n, y - 6 + h * 0.42 * (1 - (1 - abs(2 * i / n - 1)) ** 0.62)) for i in range(n + 1)]
    s.poly([(x - 4, y + h), *big, (x + w + 4, y + h)], rim, 9, texture="stone", amount=0.15)
    s.poly([(x, y + h), *top, (x + w, y + h)], colour, depth)
    if light:
        s.add_light(x + w / 2, y + h * 0.6, w * 0.6, h * 0.6, light, 0.6)


def lattice(s, x, y, w, h, colour="#7a4e2c", back="#ffb050", step=8, depth=8, glow=0.4):
    """Mashrabiya: a wooden screen of stars with light behind it."""
    s.rect(x, y, w, h, mix(back, "#000000", 0.35), depth - 5, light=mix(back, "#000000", 0.3), glow=glow)
    for i in range(int(w / step) + 1):
        for j in range(int(h / step) + 1):
            cx, cy = x + i * step, y + j * step
            for a, b in ((step / 2, 0), (0, step / 2)):
                pts = [(cx - a, cy - b), (cx + a, cy + b)]
                pts = [(min(max(p, x), x + w), min(max(q, y), y + h)) for p, q in pts]
                s.line(pts, 1, colour, depth, light="#000000")
            if x < cx < x + w and y < cy < y + h:
                s.rect(cx - 1.5, cy - 1.5, 3, 3, mix(colour, "#ffffff", 0.18), depth + 1, light="#000000")
    s.rect(x - 2, y - 2, w + 4, 3, mix(colour, "#ffffff", 0.1), depth + 4, light="#000000")
    s.rect(x - 2, y + h - 1, w + 4, 3, mix(colour, "#000000", 0.1), depth + 4, light="#000000")
    s.rect(x - 2, y - 2, 3, h + 4, colour, depth + 4, light="#000000")
    s.rect(x + w - 1, y - 2, 3, h + 4, colour, depth + 4, light="#000000")


def awning(s, x, y, w, colours=("#c83c50", "#f0e0d0"), h=16, out=24, stripe=12):
    """Cloth on a frame: soldiers can stand on its upper edge."""
    n = int(w / stripe)
    for i in range(n + 1):
        a, b = x + i * stripe, min(x + (i + 1) * stripe, x + w)
        if b > a:
            c = colours[i % len(colours)]
            s.poly([(a, y), (b, y), (b, y + h), (a, y + h)], c, out * 0.6, texture="streaks", amount=0.1)
            s.ellipse((a + b) / 2, y + h, (b - a) / 2, 4, mix(c, "#000000", 0.18), out * 0.7)
    s.pipe(x - 3, y - 3, w + 6, 4, "#a0a8b0", out)
    for i in range(1, 4):
        s.rect(x, y + h * i / 4, w, 1, "#ffffff", texture=None, shade=None) if False else None


def slab(s, x, y, w, colour="#9aa4ac", h=8, depth=26, glow=None, rail=None):
    """A platform; its upper edge is y."""
    s.rect(x, y - 3, w, 3, mix(colour, "#ffffff", 0.35), depth - 3, texture="grain", amount=0.1)
    s.rect(x, y, w, h, colour, depth, texture="streaks", amount=0.14)
    s.rect(x, y + h - 2, w, 2, mix(colour, "#000000", 0.4), depth - 4)
    for i in range(int(w / 32) + 1):
        s.rect(x + i * 32, y + 1, 1, h - 3, mix(colour, "#000000", 0.4))
    if glow:
        s.rect(x + 2, y + h - 4, w - 4, 1.5, glow, light=glow, glow=1.0)
    if rail:
        for i in range(int(w / 16) + 1):
            s.rect(x + min(i * 16, w - 2), y - 18, 2, 16, rail, depth - 14)
        s.rect(x, y - 19, w, 2, mix(rail, "#ffffff", 0.3), depth - 13)
        s.rect(x, y - 11, w, 1, rail, depth - 13)


def stairs(s, x, y0, y1, w, colour="#7c848c", steps=8, left=True, depth=12):
    for i in range(steps):
        a = i / steps
        px = x + (w * a if left else w * (1 - a) - w / steps)
        py = y1 + (y0 - y1) * a
        s.rect(px, py, w / steps, y1 - py + 4, mix(colour, "#000000", 0.25), depth - 4)
        s.rect(px, py, w / steps, 3, mix(colour, "#ffffff", 0.2), depth)


def post(s, x, y0, y1, w=6, colour="#58626c", depth=14):
    s.column(x - w / 2, y0, w, y1 - y0, colour, depth, metal=0.3)
    s.rect(x - w / 2 - 2, y1 - 6, w + 4, 6, mix(colour, "#000000", 0.2), depth + 5)
    s.rect(x - w / 2 - 1, y0, w + 2, 3, mix(colour, "#ffffff", 0.15), depth + 4)


def truss(s, x, y, w, h, colour="#c8a030", depth=10, step=None):
    step = step or h
    s.rect(x, y, w, 2, colour, depth + 2)
    s.rect(x, y + h - 2, w, 2, colour, depth + 2)
    i, at = 0, x
    while at < x + w - 1:
        b = min(at + step, x + w)
        s.line([(at, y + (h if i % 2 else 0)), (b, y + (0 if i % 2 else h))], 1.4, mix(colour, "#000000", 0.2), depth)
        s.rect(at, y, 1.5, h, colour, depth + 1)
        at, i = b, i + 1


def scaffold(s, x, y, w, floors, pole="#a8a090", deck="#8a6238", floor=48, bay=48, depth=18):
    """Poles, planks and diagonals; floors counted from the ground up. Returns the heights of the decks."""
    decks = [WALL + 4 - floor * (i + 1) for i in range(floors)]
    top = decks[-1] - 26
    at = x
    while at <= x + w + 1:
        s.column(at - 1.5, top, 3, WALL + 6 - top, pole, depth, metal=0.3)
        s.rect(at - 4, WALL + 4, 8, 3, mix(pole, "#000000", 0.4), depth + 2)
        at += bay
    for j, d in enumerate(decks):
        for i in range(int(w / bay)):
            a = x + i * bay
            if (i + j) % 2:
                s.line([(a, d + floor), (a + bay, d)], 1.4, mix(pole, "#000000", 0.25), depth - 4)
        s.rect(x, d - 14, w, 1.5, pole, depth - 6)
        for i in range(int(w / 24)):
            s.rect(x + i * 24, d - 1, 23, 5, mix(deck, pick(s, "#000000", "#ffd090"), between(s, 0, 0.25)), depth + 8, texture="streaks", amount=0.3)
        s.rect(x - 4, d + 4, w + 8, 1, mix(deck, "#000000", 0.6), depth + 4)
    return decks


# ---------------------------------------------------------------- lights and signs
def lamp(s, x, y=120, colour="#58626c", light="#80e8ff", base=WALL + 8, arm=18, both=False):
    s.column(x - 2, y, 4, base - y, colour, 20, metal=0.4)
    s.rect(x - 5, base - 8, 10, 8, mix(colour, "#000000", 0.2), 24)
    for d in ((-1, 1) if both else (1,)):
        s.line([(x, y + 1), (x + d * arm * 0.5, y - 4), (x + d * arm, y - 3)], 2.5, colour, 22)
        s.rect(x + d * arm - 7, y - 3, 14, 3, mix(colour, "#ffffff", 0.2), 24)
        s.rect(x + d * arm - 6, y, 12, 2, light, 23, light=light, glow=1.3)
        s.add_light(x + d * arm, base - 4, 46, 16, light, 0.5)


def neon(s, x, y, w, h, colour, blink=0, thick=2, glow=1.0):
    for r in ((x, y, w, thick), (x, y + h - thick, w, thick), (x, y, thick, h), (x + w - thick, y, thick, h)):
        s.rect(*r, colour, light=colour, glow=glow, blink=blink)


def sign(s, x, y, words, size=14, light="#40f0ff", back="#141a24", second=None, second_light="#ff50b0", pad=6, depth=16, blink=0, frame=None, anchor="lt"):
    """A lit sign on a dark board."""
    from PIL import ImageFont
    from paint import FONTS, arabic
    ar = any("\u0600" <= c <= "\u06FF" for c in words)
    size = max(size, 13 if ar else 9)                           # smaller letters lose their dots
    box = ImageFont.truetype(FONTS + ("segoeuib.ttf" if ar else "tahomabd.ttf"), size).getbbox(arabic(words) if ar else words, mode="1")
    w, h = box[2] - box[0] + 2 * pad + 2, box[3] - box[1] + 2 * pad
    extra = 0
    if second:
        small = max(9, int(size * 0.6))
        b2 = ImageFont.truetype(FONTS + "tahomabd.ttf", small).getbbox(second, mode="1")
        extra = b2[3] - b2[1] + 4
        w = max(w, b2[2] - b2[0] + 2 * pad + 2)
    if anchor == "m":
        x -= w / 2
    s.rect(x - 2, y - 2, w + 4, h + extra + 4, mix(back, "#ffffff", 0.28), depth + 1, radius=2, texture="grain", amount=0.1)
    s.rect(x, y, w, h + extra, back, depth, radius=1)
    s.text(x + w / 2, y + pad, words, size, light, anchor="mt", light=light, glow=0.7, blink=blink)
    if second:
        s.text(x + w / 2, y + h - 1, second, small, second_light, anchor="mt", light=second_light, glow=0.6)
    if frame:
        neon(s, x + 1, y + 1, w - 2, h + extra - 2, frame, thick=1, glow=0.9)
    return w


def hologram(s, x, y, w, h, colour="#40e8ff", kind="face", words=None, blink=False):
    """A picture of light above a projector."""
    s.rect(x + w * 0.25, y + h + 6, w * 0.5, 5, "#3a444e", 22)
    s.rect(x + w * 0.3, y + h + 5, w * 0.4, 1.5, colour, light=colour, glow=1.2)
    box = s._box(x, y, x + w, y + h)
    if box is None:
        return
    yy, xx = np.mgrid[box[1]:box[3], box[0]:box[2]]
    u, v = (xx + 0.5 - x) / w * 2 - 1, (yy + 0.5 - y) / h * 2 - 1
    if kind == "globe":
        r = np.sqrt(u * u + v * v)
        z = np.sqrt(np.maximum(1 - r * r, 0))
        a = np.where(r < 1, 0.25 + 0.5 * (np.abs(np.sin(np.arcsin(np.clip(v, -1, 1)) * 6)) < 0.22) + 0.5 * (np.abs(np.sin(np.arctan2(u, z + 1e-3) * 5)) < 0.2), 0)
    elif kind == "falcon":
        wing = (np.abs(v + 0.25 + 0.55 * np.abs(u) - 0.8 * u * u) < 0.16 * (1.15 - np.abs(u)))
        body = (np.abs(u) < 0.12 * (1 - v)) & (v > -0.35) & (v < 0.55)
        tail = (np.abs(u) < 0.08 + 0.3 * (v - 0.5)) & (v > 0.5) & (v < 0.85)
        a = np.where(wing | body | tail, 0.95, 0.06)
    elif kind == "bars":
        level = 0.2 + 0.7 * np.abs(np.sin(np.floor(u * 8) * 1.7 + x))
        a = np.where((1 - v) / 2 < level, 0.8, 0.08) * (np.abs((u * 8) % 1 - 0.5) < 0.36)
    else:
        face = (u * u / 0.32 + (v + 0.1) ** 2 / 0.5) < 1
        visor = face & (np.abs(v + 0.18) < 0.14)
        neck = (np.abs(u) < 0.2) & (v > 0.5)
        shoulders = (u * u / 0.9 + (v - 1.05) ** 2 / 0.12) < 1
        a = np.where(visor, 1.0, np.where(face | neck | shoulders, 0.5 + 0.25 * (u < 0), 0.06))
    a = a * (0.72 + 0.28 * (yy % 3 != 0)) * (0.9 + 0.1 * np.sin(yy / 5.0))
    a = np.where(a > 0.1, a, 0) if True else a
    c = rgb(colour) * a[..., None] + (a > 0.85)[..., None] * 0.25
    cover = np.where(a > 0.1, 0.8, 0).astype(np.float32)
    s.put(box, cover, (rgb(colour) * 0.3).astype(np.float32), None, light=None)
    s.light[box[1]:box[3], box[0]:box[2]] += c.astype(np.float32) * 0.8
    if blink:
        s.blinks[box[1]:box[3], box[0]:box[2]] = np.where(a > 0.5, 0b1011, s.blinks[box[1]:box[3], box[0]:box[2]])
    if words:
        s.text(x + w / 2, y + h * 0.86, words, 9, colour, anchor="mt", light=colour, glow=1.2)


def lantern(s, x, y, colour="#ffb040", hang=20):
    s.rect(x - 0.5, y - hang, 1, hang, "#2a2020", 16)
    s.rect(x - 3, y, 6, 2, "#6a4a28", 20)
    s.poly([(x - 5, y + 2), (x + 5, y + 2), (x + 3, y + 13), (x - 3, y + 13)], colour, 20, light=colour, glow=0.9)
    s.rect(x - 0.5, y + 2, 1, 11, "#6a4a28", 21, light="#000000")
    s.rect(x - 4, y + 13, 8, 2, "#6a4a28", 20)
    s.add_light(x, y + 10, 34, 34, colour, 0.45)


def cable(s, x0, y0, x1, y1, sag=14, colour="#1c2028", width=1.2, bulbs=None, depth=22):
    pts = [(x0 + (x1 - x0) * i / 16, y0 + (y1 - y0) * i / 16 + sag * 4 * (i / 16) * (1 - i / 16)) for i in range(17)]
    s.line(pts, width, colour, depth)
    if bulbs:
        for i, (px, py) in enumerate(pts[1:-1]):
            c = bulbs[i % len(bulbs)]
            s.rect(px - 1, py + 1, 2, 3, c, depth, light=c, glow=1.1, blink=(0b0011 if i % 2 else 0b1100))


# ---------------------------------------------------------------- plants
def palm(s, x, base, height, lean=6, crown=34, green="#4c8a3c", dark="#1e4a30", trunk="#8a6a48", depth=16, lights=None):
    n = max(int(height / 5), 4)
    points = [(x + lean * (i / n) ** 1.6, base - height * i / n) for i in range(n + 1)]
    for i in range(n):
        (ax, ay), (bx, by) = points[i], points[i + 1]
        w = 4.6 - 1.8 * i / n + (2 if i == 0 else 0)
        s.poly([(ax - w, ay), (ax + w, ay), (bx + w - 0.8, by), (bx - w + 0.8, by)], mix(trunk, "#000000", 0.12 if i % 2 else 0), depth + 2, texture="grain", amount=0.25)
        s.rect(ax - w, ay - 1.2, 2 * w, 1.2, mix(trunk, "#000000", 0.45))
        s.rect(ax - w, ay - 4, 1.5, 3, mix(trunk, "#ffffff", 0.3))
        if lights and i % 3 == 1:
            s.rect(ax - w, ay - 2.4, 2 * w, 1.4, lights, light=lights, glow=1.0)
    tx, ty = points[-1]
    fronds = 15
    for k in range(fronds):
        side = -1 if k % 2 else 1
        u = (k // 2 + 0.4) / (fronds / 2)
        angle = math.radians(74 - 150 * u + between(s, -6, 6))
        length = crown * between(s, 0.85, 1.12)
        drop = crown * (0.35 + 0.5 * u)
        spine = []
        for i in range(11):
            t = i / 10
            spine.append((tx + side * math.cos(angle) * length * t, ty - math.sin(angle) * length * t + drop * t * t))
        tone = mix(dark, green, between(s, 0.25, 0.7) if k < 9 else between(s, 0.6, 1.0))
        for i in range(1, 11):
            (ax, ay), (bx, by) = spine[i - 1], spine[i]
            leaf = crown * 0.26 * math.sin(math.pi * min(i / 10 * 0.85 + 0.15, 1)) + 2
            for v in (0.0, 0.5):
                px, py = ax + (bx - ax) * v, ay + (by - ay) * v
                s.line([(px, py), (px + side * leaf * 0.55, py + leaf * 0.85)], 1.1, mix(tone, "#000000", 0.22), depth + 6)
                s.line([(px, py), (px + side * leaf * 0.85, py + leaf * 0.12)], 1.1, mix(tone, "#e8ff90", 0.2), depth + 7)
        s.line(spine, 1.3, mix(tone, "#ffffa0", 0.35), depth + 8)
    for k in range(5):
        s.ball(tx + between(s, -4, 4), ty + between(s, 1, 6), 2, "#a05a20", depth + 8)


def bush(s, x, base, w, h, green="#4a7c38", dark="#1c4028", depth=18, flowers=None):
    for i in range(int(w * h / 14)):
        u, v = between(s, -1, 1), s.rng.random()
        if u * u + v * v > 1:
            continue
        px, py = x + u * w / 2, base - v * h
        c = mix(dark, green, min(1, 0.2 + v * 0.8 - u * 0.15 + between(s, -0.1, 0.1)))
        s.ellipse(px, py, between(s, 1.4, 2.8), between(s, 1, 2), c, depth + v * 6)
        if flowers and s.rng.random() < 0.07:
            s.rect(px, py - 1, 2, 2, pick(s, *flowers), depth + 10)


def planter(s, x, w=44, base=WALL + 10, colour="#a8a098", glow=None, green="#4a7c38", flowers=None):
    bush(s, x + w / 2, base - 12, w - 4, 14, green=green, flowers=flowers)
    s.rect(x, base - 14, w, 14, colour, 22, texture="stone", amount=0.12)
    s.rect(x - 2, base - 16, w + 4, 4, mix(colour, "#ffffff", 0.25), 26)
    if glow:
        s.rect(x + 2, base - 3, w - 4, 1.5, glow, light=glow, glow=1.0)


# ---------------------------------------------------------------- things of war and of every day
def crate(s, x, base, size=22, colour="#6a7444", mark="#e8e0a0", depth=22):
    y = base - size
    s.rect(x, y, size, size, colour, depth, texture="streaks", amount=0.24)
    for r in ((x, y, size, 3), (x, base - 3, size, 3), (x, y, 3, size), (x + size - 3, y, 3, size)):
        s.rect(*r, mix(colour, "#ffffff", 0.14), depth + 3, texture="streaks", amount=0.2)
    s.line([(x + 3, base - 3), (x + size - 3, y + 3)], 2.5, mix(colour, "#ffffff", 0.07), depth + 2)
    s.rect(x + size * 0.3, y + size * 0.4, size * 0.4, 2, mark)


def sandbags(s, x, base, across=4, rows=3, colour="#a89870", depth=24):
    for j in range(rows):
        n = across - j // 2
        for i in range(n):
            cx = x + (i + (0.5 if j % 2 else 0) + j // 2 * 0.5) * 15 + 7
            cy = base - 4 - j * 7
            s.ellipse(cx, cy, 8.4, 4.4, mix(colour, "#000000", between(s, 0, 0.18)), depth + 3 - j, texture="grain", amount=0.24)
            s.line([(cx - 7, cy - 1), (cx, cy - 2.6), (cx + 6, cy - 1.5)], 1, mix(colour, "#ffffff", 0.35))
            s.rect(cx + 6, cy - 1, 2, 2, mix(colour, "#000000", 0.4))


def drum(s, x, base, colour="#a03828", h=24, w=16, band="#e8c040", depth=20):
    s.column(x, base - h, w, h, colour, depth, metal=0.3, texture="streaks", amount=0.16)
    for y in (0.0, 0.33, 0.66, 0.96):
        s.column(x - 0.6, base - h + h * y - 0.5, w + 1.2, 2, mix(colour, "#ffffff", 0.15), depth + 1)
    s.column(x, base - h * 0.58, w, 5, band, depth + 0.4)


def container(s, x, base, w=120, h=50, colour="#2c6a8c", words=None, depth=14, light="#ffffff"):
    y = base - h
    s.rect(x, y, w, h, colour, depth, texture="streaks", amount=0.24)
    at = x + 6
    while at < x + w - 6:
        s.rect(at, y + 5, 3, h - 10, mix(colour, "#000000", 0.28), depth - 2)
        s.rect(at + 3, y + 5, 1, h - 10, mix(colour, "#ffffff", 0.22))
        at += 7
    for r in ((x, y, w, 4), (x, base - 5, w, 5), (x, y, 5, h), (x + w - 5, y, 5, h)):
        s.rect(*r, mix(colour, "#ffffff", 0.1), depth + 4, texture="grain", amount=0.2)
    for i in range(int(w / 18)):
        a, b = between(s, x, x + w - 10), between(s, y, base - 8)
        s.rect(a, b, between(s, 2, 8), between(s, 3, 9), mix("#7a4020", colour, 0.35), texture="grain", amount=0.4)
    if words:
        s.text(x + w / 2, y + h / 2 - 8, words, 16, mix(light, colour, 0.05), anchor="mt", font="impact.ttf")


def generator(s, x, base, colour="#8a9048", glow="#60ff90", depth=20):
    s.rect(x, base - 32, 46, 30, colour, depth, texture="streaks", amount=0.2)
    s.rect(x - 2, base - 35, 50, 4, mix(colour, "#ffffff", 0.2), depth + 4)
    for i in range(6):
        s.rect(x + 4, base - 28 + i * 3, 18, 1.4, "#1a1c14", depth - 2)
    s.rect(x + 27, base - 28, 14, 10, "#101820", depth - 1)
    s.rect(x + 29, base - 26, 10, 2, glow, light=glow, glow=1.0, blink=0b0101)
    s.rect(x + 29, base - 22, 6, 2, glow, light=glow, glow=0.8, blink=0b1010)
    for i in range(3):
        s.rect(x + 28 + i * 5, base - 13, 3, 3, pick(s, "#ff5040", "#ffd040", "#60ff90"), light="#803020", glow=0.6)
    s.rect(x + 2, base - 3, 42, 3, "#26261e", depth - 4)


def hovercar(s, x, base, colour="#c83048", wreck=False, flip=False, glow="#50d8ff", w=96):
    """A car without wheels. Its roof is at base - 34."""
    def p(u, v):
        return (x + (w - u * w / 96 if flip else u * w / 96), base - v)
    body = [p(0, 12), p(6, 22), p(26, 25), p(38, 35), p(66, 35), p(80, 24), p(95, 20), p(96, 10), p(88, 5), p(8, 5)]
    s.poly(body, colour, 26, texture="streaks", amount=0.1)
    s.poly([p(29, 25), p(39, 33), p(51, 33), p(51, 24)], "#182430", 24)
    s.poly([p(54, 24), p(54, 33), p(65, 33), p(76, 24)], "#182430", 24)
    s.line([p(31, 25), p(40, 32)], 1, "#80b0c8"); s.line([p(56, 25), p(62, 32)], 1, "#80b0c8")
    s.line([p(4, 17), p(30, 19), p(92, 16)], 1.5, mix(colour, "#ffffff", 0.45))
    s.line([p(6, 8), p(90, 8)], 3, mix(colour, "#000000", 0.45), 27)
    for u in (20, 74):
        cx, cy = p(u, 5)
        s.ellipse(cx, cy, 13, 5, "#2a323a", 28)
        if not wreck:
            s.ellipse(cx, cy + 2, 10, 3, glow, 28, light=glow, glow=1.2)
            s.add_light(cx, base + 3, 26, 9, glow, 0.6)
    a, b = p(94, 17)
    s.rect(a - 2, b, 4, 4, "#fff0b0", 28, light="#fff0b0", glow=0.0 if wreck else 1.2)
    a, b = p(2, 16)
    s.rect(a - 1, b, 3, 4, "#ff3030", 28, light="#ff3030", glow=0.0 if wreck else 1.0)
    if wreck:
        for _ in range(26):
            u, v = between(s, 8, 90), between(s, 6, 32)
            q = p(u, v)
            s.ellipse(*q, between(s, 1, 6), between(s, 1, 4), mix("#1c1614", "#5a3a24", s.rng.random()), 27, texture="grain", amount=0.4) if v < 24 or 38 < u < 66 else None


def barrier(s, x, base, w=46, colours=("#f0c030", "#2a2a2a"), depth=24):
    s.poly([(x + 3, base - 20), (x + w - 3, base - 20), (x + w, base), (x, base)], "#a0a4a4", depth, texture="grain", amount=0.2)
    for i in range(int(w / 8)):
        a = x + 5 + i * 8
        s.poly([(a, base - 8), (a + 4, base - 16), (a + 8, base - 16), (a + 4, base - 8)], colours[i % 2], depth + 1)


def antenna(s, x, y, h, colour="#a0a8b0", light="#ff3030"):
    s.rect(x - 0.7, y - h, 1.5, h, colour, 10)
    for i in range(3):
        s.rect(x - 5 + i, y - h * (0.4 + 0.18 * i), 10 - 2 * i, 1, colour, 10)
    s.rect(x - 1, y - h - 2, 3, 3, light, 11, light=light, glow=1.2, blink=0b0011)


def cooler(s, x, y, colour="#b8bcc0", depth=14):
    s.rect(x, y, 26, 18, colour, depth, texture="streaks", amount=0.14)
    s.ellipse(x + 10, y + 9, 7, 7, "#3a4048", depth - 2)
    s.line([(x + 5, y + 5), (x + 15, y + 13)], 1.4, "#7c848c"); s.line([(x + 5, y + 13), (x + 15, y + 5)], 1.4, "#7c848c")
    for i in range(4):
        s.rect(x + 19, y + 4 + i * 3, 5, 1, mix(colour, "#000000", 0.5))
    s.rect(x - 1, y + 17, 28, 2, mix(colour, "#000000", 0.4), depth - 3)


def banner(s, x, y, w, h, colour="#b02838", mark="#f0d060", depth=16, torn=True):
    edge = [(x + w, y), (x + w, y + h - 6)]
    n = 7
    for i in range(n + 1):
        edge.append((x + w - w * i / n, y + h - (between(s, 0, 9) if torn else (6 if i % 2 else 0))))
    s.poly([(x, y), *edge], colour, depth, texture="streaks", amount=0.2)
    s.pipe(x - 3, y - 3, w + 6, 4, "#8a7050", depth + 4)
    cx, cy, r = x + w / 2, y + h * 0.42, w * 0.3
    s.ellipse(cx, cy, r, r, mark, depth)
    s.ellipse(cx, cy, r * 0.76, r * 0.76, mix(colour, "#000000", 0.25), depth)
    s.poly([(cx + math.cos(math.radians(-90 + 144 * i)) * r * 0.7, cy + math.sin(math.radians(-90 + 144 * i)) * r * 0.7) for i in range(5)], mark, depth)


def kiosk(s, x, base, w=60, colour="#d8dce0", light="#ff9030", words="كرك", sub="KARAK", depth=16):
    """A tea stall; its roof is at base - 50."""
    s.rect(x, base - 46, w, 46, colour, depth, texture="streaks", amount=0.1, radius=3)
    s.rect(x + 5, base - 36, w - 10, 18, "#2a2018", depth - 6, light=mix(light, "#000000", 0.55), glow=0.5)
    for i in range(int((w - 14) / 7)):
        s.rect(x + 8 + i * 7, base - 24, 4, 6, pick(s, "#c04030", "#e0c050", "#60a0a0", "#f0f0e0"), depth - 5)
    s.rect(x + 2, base - 18, w - 4, 3, mix(colour, "#ffffff", 0.3), depth + 8)
    s.rect(x, base - 14, w, 10, mix(colour, light, 0.5), depth + 1)
    s.rect(x - 4, base - 50, w + 8, 6, mix(colour, light, 0.65), depth + 12)
    s.rect(x - 4, base - 45, w + 8, 1.4, light, light=light, glow=1.0)
    sign(s, x + w / 2, base - 74, words, 10, light=light, second=sub, second_light="#fff0c0", anchor="m", pad=3, depth=depth + 2)


def drone_pad(s, x, base, w=70, glow="#ffb030"):
    s.poly([(x, base), (x + 8, base - 10), (x + w - 8, base - 10), (x + w, base)], "#5a626a", 24, texture="grain", amount=0.15)
    s.rect(x + 8, base - 12, w - 16, 3, "#8a929a", 26)
    s.rect(x + 12, base - 6, w - 24, 2, glow, light=glow, glow=1.0, blink=0b0110)


def viaduct(s, x0, x1, y=70, pillar=220, colour="#c0b8ac", glow="#40c8ff", train=None):
    """The raised metro: a beam on pillars, and maybe a train on it."""
    at = x0 + pillar / 2
    while at < x1:
        s.column(at - 11, y + 14, 22, WALL + 4 - y - 14, colour, 6, bulge=9, texture="stone", amount=0.12)
        s.poly([(at - 34, y + 14), (at + 34, y + 14), (at + 12, y + 34), (at - 12, y + 34)], mix(colour, "#000000", 0.1), 16, texture="stone", amount=0.12)
        s.rect(at - 14, WALL - 8, 28, 13, mix(colour, "#000000", 0.2), 18, texture="stone", amount=0.2)
        s.rect(at - 1, y + 40, 2, 70, glow, light=glow, glow=0.8)
        at += pillar
    if train is not None:
        tx, tw = train
        s.rect(tx, y - 32, tw, 28, "#d8e4ec", 10, radius=5)
        s.rect(tx + 6, y - 26, tw - 12, 11, "#16283a", 8)
        for i in range(int((tw - 20) / 18)):
            s.rect(tx + 10 + i * 18, y - 25, 14, 9, "#ffe0a0", light="#ffd890", glow=0.4)
        s.rect(tx, y - 11, tw, 3, "#2878c8")
        for i in range(int(tw / 64)):
            s.rect(tx + 60 + i * 64, y - 31, 1, 26, "#6a7884")
    s.rect(x0, y - 6, x1 - x0, 5, mix(colour, "#ffffff", 0.18), 14, texture="grain", amount=0.1)
    s.fade(x0, y - 1, x1 - x0, 17, colour, mix(colour, "#000000", 0.25), 20, texture="stone", amount=0.1)
    s.rect(x0, y + 5, x1 - x0, 1.5, glow, light=glow, glow=1.0)
    for i in range(int((x1 - x0) / 55) + 1):
        s.rect(x0 + i * 55, y - 1, 1, 17, mix(colour, "#000000", 0.4))


def holes(s, x0, y0, x1, y1, count):
    """Bullet marks."""
    for _ in range(count):
        x, y = between(s, x0, x1), between(s, y0, y1)
        if not s.solid[int(y) - 2:int(y) + 3, int(x) - 2:int(x) + 3].all():
            continue                                        # in the air
        s.ellipse(x, y, 2.2, 2.0, "#c8c0b8")
        s.ellipse(x + 0.4, y + 0.4, 1.3, 1.2, "#1c1818")


def soot(s, x, y, rx, ry, strength=0.6):
    box = s._box(x - rx, y - ry, x + rx, y + ry)
    if box is None:
        return
    yy, xx = np.mgrid[box[1]:box[3], box[0]:box[2]]
    d = np.sqrt(((xx - x) / rx) ** 2 + ((yy - y) / ry) ** 2) + (s.grain[box[1]:box[3], box[0]:box[2]] - 0.5) * 0.7
    s.colour[box[1]:box[3], box[0]:box[2]] *= (1 - np.clip(1 - d, 0, 1) * strength)[..., None]
