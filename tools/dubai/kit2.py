"""More scenery: the sea, the desert, workshops and villas."""
import math

import numpy as np

from kit import *
from paint import fractal, mix, noise, rgb


# ---------------------------------------------------------------- floors
def boardwalk(s, x0, x1, colour="#b08a62", glow="#50e0ff", wall=WALL, front="#3c7c94"):
    """Planks of a quay; in front of it the wall and the water."""
    s.fade(x0, wall, x1 - x0, 256 - wall, mix(colour, "#000000", 0.2), mix(colour, "#fff0d0", 0.1), None, texture="streaks", amount=0.2)
    box = s._box(x0, wall, x1, 288)
    s.depth[box[1]:box[3], box[0]:box[2]] = (2 + (np.arange(box[1], box[3]) - wall) * 0.5)[:, None]
    y, step, row = wall, 4.0, 0
    while y < 256:
        s.rect(x0, y, x1 - x0, 1, mix(colour, "#000000", 0.42))
        s.rect(x0, y + 1, x1 - x0, 1, mix(colour, "#ffffff", 0.16))
        at = x0 + (row * 37) % 90
        while at < x1:
            s.rect(at, y, 1, step, mix(colour, "#000000", 0.45))
            if s.rng.random() < 0.4:
                s.rect(at + 1, y + 2, 89, step - 2, mix(colour, pick(s, "#000000", "#ffe0b0", "#604020"), between(s, 0.05, 0.18)), texture="streaks", amount=0.25)
            for q in (3, -4):
                s.rect(at + q, y + step / 2, 1, 1, mix(colour, "#000000", 0.5))
            at += 90
        y += step
        step, row = step * 1.24, row + 1
    s.rect(x0, 256, x1 - x0, 4, mix(colour, "#ffffff", 0.28), 34, texture="streaks", amount=0.15)
    s.rect(x0, 260, x1 - x0, 6, mix(colour, "#000000", 0.4), 30, texture="streaks", amount=0.3)
    s.rect(x0, 261, x1 - x0, 1.5, glow, light=glow, glow=0.8)
    for i in range(int((x1 - x0) / 64)):
        s.column(x0 + 20 + i * 64, 262, 9, 18, mix(colour, "#201810", 0.5), 26)
    sea(s, x0, x1, 272, front)


def sea(s, x0, x1, y0, colour="#2c7894", bright="#c0f4ff", y1=288, depth=0):
    """Water that glitters: its sparks blink."""
    s.fade(x0, y0, x1 - x0, y1 - y0, mix(colour, bright, 0.22), mix(colour, "#001020", 0.35), depth)
    for i in range(int((x1 - x0) * (y1 - y0) / 60)):
        x, y = between(s, x0, x1), between(s, y0 + 1, y1 - 1)
        n = between(s, 4, 18) * (0.5 + (y - y0) / max(y1 - y0, 1))
        s.line([(x, y), (x + n / 2, y - 0.6), (x + n, y)], 1, mix(colour, pick(s, bright, "#001828"), between(s, 0.25, 0.6)))
    for i in range(int((x1 - x0) / 26)):
        x, y = between(s, x0, x1), between(s, y0 + 1, y1 - 2)
        s.rect(x, y, between(s, 2, 6), 1, bright, light=bright, glow=0.5, blink=1 << int(s.rng.integers(4)))


def marble(s, x0, x1, colour="#d8d0c4", dark="#8a7a68", gold="#e8c060", wall=WALL):
    """A polished floor with a pattern."""
    ground(s, x0, x1, colour, joint=0.82, tile=64, kerb=mix(gold, "#604020", 0.4), low=mix(dark, "#101020", 0.6), texture="stone", rough=0.07, glow=gold)
    at = x0 + 32
    while at < x1 - 30:
        for k, c in ((1.0, dark), (0.7, colour), (0.42, gold)):
            s.poly([(at + 32 - 26 * k, 237), (at + 32, 237 - 9 * k), (at + 32 + 26 * k, 237), (at + 32, 237 + 9 * k)], c, texture="grain", amount=0.08)
        at += 128


# ---------------------------------------------------------------- the marina
def yacht(s, x, base, w=300, colour="#f0ece4", trim="#2c4c70", glow="#50e0ff", name="نجمة"):
    """A yacht behind the quay; its lower deck is at base - 50, the upper one at base - 88."""
    y = base
    s.poly([(x, y - 48), (x + w * 0.86, y - 48), (x + w, y - 62), (x + w * 0.93, y - 20), (x + w * 0.86, y), (x + 14, y), (x + 2, y - 20)], colour, -2, texture="grain", amount=0.05)
    s.poly([(x + 2, y - 18), (x + w * 0.925, y - 18), (x + w * 0.86, y), (x + 14, y)], mix(colour, trim, 0.7), -2, texture="grain", amount=0.08)
    s.line([(x + 4, y - 40), (x + w * 0.9, y - 40), (x + w * 0.98, y - 54)], 2, trim, 0)
    s.rect(x + 8, y - 22, w * 0.83, 1.6, glow, light=glow, glow=1.0)
    for i in range(int(w / 34)):
        s.ellipse(x + 26 + i * 30, y - 31, 6, 3.6, "#c8a878", 1); s.ellipse(x + 26 + i * 30, y - 31, 4.6, 2.6, "#182838", 0, light="#ffd890" if i % 3 == 0 else None, glow=0.5)
    s.poly([(x + 22, y - 50), (x + w * 0.70, y - 50), (x + w * 0.62, y - 86), (x + 34, y - 86)], mix(colour, "#d0c8bc", 0.3), -8, texture="grain", amount=0.05)
    s.poly([(x + 36, y - 56), (x + w * 0.675, y - 56), (x + w * 0.615, y - 80), (x + 42, y - 80)], "#182c40", -10)
    for i in range(int(w * 0.55 / 26)):
        s.rect(x + 46 + i * 26, y - 78, 22, 20, "#28445c", -11)
        if i % 2 == 0:
            s.fade(x + 46 + i * 26, y - 78, 22, 20, "#ffd8a0", "#a87848", -11, light="#a07040", glow=0.45)
        s.line([(x + 48 + i * 26, y - 60), (x + 58 + i * 26, y - 77)], 1, "#80b0c8")
    s.poly([(x + 70, y - 90), (x + w * 0.52, y - 90), (x + w * 0.44, y - 112), (x + 84, y - 112)], mix(colour, "#d0c8bc", 0.2), -14, texture="grain", amount=0.05)
    s.poly([(x + 84, y - 94), (x + w * 0.49, y - 94), (x + w * 0.44, y - 108), (x + 92, y - 108)], "#182c40", -15)
    s.line([(x + w * 0.3, y - 112), (x + w * 0.27, y - 140)], 3, colour, -14)
    s.rect(x + w * 0.27 - 12, y - 140, 24, 2.5, colour, -13)
    s.ball(x + w * 0.27, y - 145, 5, colour, -14)
    for yy, a, b in ((50, 0, 0.88), (88, 26, 0.68)):
        slab(s, x + a, y - yy, w * b - a, mix(colour, "#c0a880", 0.25), h=5, depth=4, glow=glow, rail="#d8d8d8")
    s.text(x + w * 0.72, y - 39, name, 10, trim)


def palms(s, places, base=WALL + 8, green="#5c8c40", dark="#28503c", lights=None, trunk="#9a7450"):
    for x, h, lean in places:
        palm(s, x, base, h, lean, 38, green=green, dark=dark, lights=lights, trunk=trunk)


def railing(s, x0, x1, y=WALL, colour="#d8d4cc", h=26, glow=None, glass=None):
    if glass:
        s.rect(x0, y - h + 4, x1 - x0, h - 4, glass, 4)
        for i in range(int((x1 - x0) / 40)):
            s.line([(x0 + 6 + i * 40, y - 3), (x0 + 24 + i * 40, y - h + 6)], 1.5, mix(glass, "#ffffff", 0.4))
    at = x0
    while at <= x1:
        s.rect(at - 1, y - h, 3, h + 3, colour, 12)
        at += 40 if glass else 20
    s.rect(x0, y - h - 2, x1 - x0, 3, mix(colour, "#ffffff", 0.3), 15)
    if not glass:
        s.rect(x0, y - h * 0.5, x1 - x0, 1.5, mix(colour, "#000000", 0.15), 13)
    if glow:
        s.rect(x0, y - h + 2, x1 - x0, 1, glow, light=glow, glow=0.9)


def parasol(s, x, base, colours=("#e86050", "#f8ecd8"), w=52):
    s.rect(x - 1.2, base - 44, 2.5, 44, "#c8b898", 14)
    n = 8
    for i in range(n):
        a, b = x - w / 2 + w * i / n, x - w / 2 + w * (i + 1) / n
        s.poly([(a, base - 40), (x, base - 58), (b, base - 40), ((a + b) / 2, base - 37)], colours[i % 2], 20)
    for d in (-1, 1):
        s.rect(x + d * 15 - 6, base - 11, 12, 2.5, "#e0d4c0", 18); s.rect(x + d * 15 + d * 5 - 1, base - 21, 2, 20, "#c8b898", 16)
        s.rect(x + d * 15 - 5, base - 9, 1.5, 9, "#a89878", 16)
    s.rect(x - 9, base - 17, 18, 2.5, "#f0e8d8", 20)


# ---------------------------------------------------------------- the desert
def dune_line(s, y, amount, seed, colour, dark, cell=180, bright=0.35, light_from=1):
    """A ridge across a far picture: lit on one side, dark on the other."""
    f = fractal(1, s.w + 1, cell, seed, 3)[0]
    f = np.convolve(np.pad(f, 6, mode="edge"), np.ones(13) / 13, "valid")
    top = y - (f[:s.w + 1] - 0.5) * 2 * amount
    slope = np.gradient(top)[:s.w] * light_from
    for x in range(s.w):
        t = int(max(top[x], 0))
        yy = np.arange(t, s.h)
        fold = np.sin((yy - t) * 0.10 + x * 0.013 + f[x] * 9) * 0.10
        lit = np.clip(0.5 + slope[x] * 2.2 + fold - (yy - t) * 0.004, 0, 1)[:, None]
        c = rgb(dark) * (1 - lit) + rgb(colour) * lit
        c = c * (1 + 0.05 * (s.grain[t:, x][:, None] * 2 - 1))
        s.colour[t:, x] = c
        if t < s.h:
            s.colour[t, x] = mix(colour, "#fff4d0", bright)
        s.light[t:, x] = 0


def dune(s, x0, x1, top, base=FEET + 2, colour="#d8a868", dark="#a06c3c", depth=-6, lean=0.6):
    """A hill of sand on the map itself, behind the way."""
    n = 40
    peak = x0 + (x1 - x0) * lean
    def height(x):
        t = (x - x0) / (peak - x0) if x < peak else (x1 - x) / (x1 - peak)
        return max(0.0, min(1, t)) ** (1.25 if x < peak else 0.8)
    pts = [(x0 + (x1 - x0) * i / n, base - (base - top) * height(x0 + (x1 - x0) * i / n)) for i in range(n + 1)]
    s.poly([(x0, base), *pts, (x1, base)], colour, depth, texture="stone", amount=0.09)
    shade = [(peak, top)] + [(peak + (x1 - peak) * i / 12, base - (base - top) * height(peak + (x1 - peak) * i / 12)) for i in range(1, 13)]
    inner = [(peak + (x1 - peak) * 0.25 * math.sin(i / 8 * 3.1) - (peak - x0) * 0.10 * i / 8, top + (base - top) * i / 8) for i in range(9)]
    s.poly([*shade, (x1, base), *reversed(inner)], mix(colour, dark, 0.55), depth, texture="stone", amount=0.09)
    s.line(pts, 1.3, mix(colour, "#fff0c0", 0.5))
    for i in range(int((x1 - x0) / 9)):
        x = between(s, x0 + 8, peak)
        h = height(x)
        y = base - (base - top) * h * between(s, 0.05, 0.9)
        m = between(s, 8, 26)
        s.line([(x, y), (x + m * 0.5, y - 1.5), (x + m, y - 1.5)], 1, mix(colour, pick(s, "#fff0c0", dark), 0.35))


def solar(s, x, base, w=110, h=60, blink=False):
    """A mirror on a mast that follows the sun."""
    s.column(x + w / 2 - 3, base - h, 6, h, "#a8a8a4", 6, metal=0.3)
    s.poly([(x + w / 2 - 12, base), (x + w / 2 + 12, base), (x + w / 2 + 5, base - 9), (x + w / 2 - 5, base - 9)], "#888078", 10)
    a, b = base - h - 22, base - h + 14
    s.poly([(x + 10, a), (x + w, a), (x + w - 10, b), (x, b)], "#d8dce0", 14)
    s.poly([(x + 12, a + 2), (x + w - 3, a + 2), (x + w - 12, b - 2), (x + 3, b - 2)], "#1c3c78", 14)
    for i in range(1, 7):
        u = i / 7
        s.line([(x + 12 + (w - 15) * u, a + 2), (x + 3 + (w - 15) * u, b - 2)], 1, "#80a0d0")
    for j in (0.33, 0.66):
        s.line([(x + 12 - 9 * j, a + 2 + (b - a - 4) * j), (x + w - 3 - 9 * j, a + 2 + (b - a - 4) * j)], 1, "#80a0d0")
    s.poly([(x + 30, a + 3), (x + 48, a + 3), (x + 34, b - 3), (x + 16, b - 3)], "#6c9cdc", 14, light="#284878", glow=0.6)


def tank_farm(s, x, base, r=46, h=74, colour="#d4ccc0", words=None):
    s.column(x - r, base - h, 2 * r, h, colour, 0, bulge=16, texture="streaks", amount=0.18)
    s.ellipse(x, base - h, r, 7, mix(colour, "#ffffff", 0.25), 14)
    for yy in (0.25, 0.5, 0.75):
        s.column(x - r, base - h * yy, 2 * r, 1.4, mix(colour, "#000000", 0.35), 1, bulge=16)
    for i in range(9):
        s.line([(x - r + 14 + i * 4, base - 4 - i * h / 9.5), (x - r + 20 + i * 4, base - 4 - (i + 1) * h / 9.5)], 1.6, "#585048", 20)
    if words:
        s.text(x, base - h * 0.66, words, 14, "#a03828", anchor="mt", font="impact.ttf")
    s.rect(x - r, base - 5, 2 * r, 6, mix(colour, "#402010", 0.5), 18)


def pipeline(s, x0, x1, y, r=8, colour="#c89858", depth=16, legs=None, base=WALL + 6, band="#b03c28"):
    s.pipe(x0, y, x1 - x0, 2 * r, colour, depth, texture="streaks", amount=0.2)
    at = x0 + 30
    while at < x1:
        s.pipe(at, y - 2, 7, 2 * r + 4, mix(colour, "#000000", 0.15), depth + 1)
        if legs:
            s.rect(at + 1, y + 2 * r, 5, base - y - 2 * r, mix(colour, "#302018", 0.55), depth - 6)
            s.rect(at - 5, base - 4, 17, 5, "#8c8478", depth)
        at += legs or 90
    at = x0 + 70
    while at < x1:
        s.pipe(at, y, 10, 2 * r, band, depth + 0.5)
        at += 230


def tent(s, x, base, w=110, h=54, colour="#c8b088", stripe="#7a3c2c"):
    s.poly([(x, base), (x + w * 0.2, base - h * 0.8), (x + w * 0.5, base - h), (x + w * 0.8, base - h * 0.8), (x + w, base)], colour, 4, texture="streaks", amount=0.2)
    for u in (0.12, 0.3, 0.7, 0.88):
        s.line([(x + w * u, base), (x + w * (0.5 + (u - 0.5) * 0.5), base - h * 0.93)], 3, stripe, 5)
    s.poly([(x + w * 0.38, base), (x + w * 0.5, base - h * 0.72), (x + w * 0.62, base)], "#2c1c18", -4)
    for a, b in ((x, x - 18), (x + w, x + w + 18)):
        s.line([(a + (8 if b < a else -8), base - h * 0.3), (b, base + 3)], 1, "#e8dcc0", 8)


def crane(s, x, base, h=150, colour="#c84c30", depth=1):
    """A gantry crane of the port, for the far picture."""
    for dx in (0, h * 0.2):
        s.rect(x + dx, base - h * 0.7, 2.4, h * 0.7, colour, depth)
    s.rect(x - h * 0.42, base - h * 0.7, h * 0.9, 2.4, colour, depth)
    s.line([(x + 1, base - h), (x - h * 0.4, base - h * 0.7)], 1, colour, depth)
    s.line([(x + 1, base - h), (x + h * 0.45, base - h * 0.7)], 1, colour, depth)
    s.rect(x, base - h, 2.4, h * 0.3, colour, depth)
    s.line([(x + 1, base - h * 0.2), (x + h * 0.2, base - h * 0.68)], 1, colour, depth)
    s.rect(x - h * 0.24, base - h * 0.7, 1, h * 0.2, mix(colour, "#000000", 0.3), depth)
    s.rect(x - h * 0.24 - 4, base - h * 0.5, 9, 4, mix(colour, "#ffd080", 0.4), depth)
    s.rect(x, base - h - 2, 2, 2, "#ff5040", light="#ff5040", glow=1.0)


# ---------------------------------------------------------------- workshops
def graffiti(s, x, y, w, h, words, colours=("#ff4c78", "#ffd040", "#40d8e8"), size=26, seed=0):
    """Paint on a wall: clouds of colour, letters with an outline, drops."""
    rng = np.random.default_rng(int(x) + seed)
    for i in range(7):
        cx, cy = x + w * rng.uniform(0.08, 0.92), y + h * rng.uniform(0.2, 0.8)
        s.ellipse(cx, cy, w * rng.uniform(0.10, 0.2), h * rng.uniform(0.2, 0.38), mix(colours[i % len(colours)], "#303040", rng.uniform(0.1, 0.45)), texture="stone", amount=0.2)
    for dx, dy in ((-2, 0), (2, 0), (0, -2), (0, 2), (2, 2), (3, 3)):
        s.text(x + w / 2 + dx, y + h / 2 - size * 0.42 + dy, words, size, "#181420", anchor="mt", font="impact.ttf")
    s.text(x + w / 2, y + h / 2 - size * 0.42, words, size, colours[0], anchor="mt", font="impact.ttf")
    s.text(x + w / 2 - 1, y + h / 2 - size * 0.42 - 1, words, size, mix(colours[1], "#ffffff", 0.2), anchor="mt", font="impact.ttf")
    for i in range(6):
        s.rect(x + w * rng.uniform(0.15, 0.85), y + h * 0.68, 1.4, rng.uniform(4, h * 0.4), colours[i % len(colours)])


def shutter(s, x, y, w, h, colour="#7c8894", open_=0.0, back="#1c1820", light=None):
    s.rect(x - 4, y - 5, w + 8, h + 5, mix(colour, "#000000", 0.35), 10, texture="grain", amount=0.15)
    s.rect(x, y, w, h, back, -10)
    if light:
        s.fade(x, y, w, h, mix(light, back, 0.35), mix(light, back, 0.7), -10, light=mix(light, back, 0.6), glow=0.4)
    hh = h * (1 - open_)
    at = y
    while at < y + hh:
        s.pipe(x, at, w, 5, colour, 2, metal=0.1, texture="streaks", amount=0.22)
        at += 5
    s.rect(x, y + hh - 3, w, 4, mix(colour, "#f0c030", 0.6), 6)


def hall(s, x, top, w, colour="#8c9498", roof="saw", trim="#5c6468", base=WALL, rust=0.5):
    """A workshop of corrugated metal."""
    s.rect(x, top, w, base - top, colour, 0, texture="streaks", amount=0.22)
    at = x
    while at < x + w:
        s.rect(at, top, 1.6, base - top, mix(colour, "#000000", 0.2), -1); s.rect(at + 2, top, 1, base - top, mix(colour, "#ffffff", 0.16))
        at += 6
    for i in range(int(w * rust / 9)):                       # rust runs down
        px, py = between(s, x, x + w - 6), between(s, top, base - 24)
        s.fade(px, py, between(s, 2, 7), between(s, 8, 40), mix("#8c4420", colour, 0.35), colour, None, texture="grain", amount=0.4)
    if roof == "saw":
        n = max(int(w / 64), 1)
        for i in range(n):
            a, b = x + w * i / n, x + w * (i + 1) / n
            s.poly([(a, top), (a, top - 26), (b, top)], mix(colour, "#000000", 0.12), 4, texture="streaks", amount=0.2)
            s.poly([(a + 3, top - 3), (a + 3, top - 20), (a + 26, top - 11), (a + 26, top - 3)], "#486078", 2, light="#203848", glow=0.4)
            s.line([(a, top - 26), (b, top)], 2, mix(colour, "#ffffff", 0.3), 8)
    elif roof == "round":
        pts = [(x + w * i / 24, top - 30 * math.sin(math.pi * i / 24)) for i in range(25)]
        s.poly([(x, top + 1), *pts, (x + w, top + 1)], mix(colour, "#ffffff", 0.08), 2, texture="streaks", amount=0.2)
        s.line(pts, 2.5, mix(colour, "#ffffff", 0.35), 8)
    s.rect(x - 3, top - 2, w + 6, 5, trim, 12, texture="grain", amount=0.2)
    s.rect(x, base - 16, w, 16, mix(colour, "#302820", 0.45), 3, texture="stone", amount=0.25)


def car_stack(s, x, base, n=3, w=92):
    """Old cars on top of one another; the roof of the highest is at base - 24 n - 8."""
    for j in range(n):
        colour = pick(s, "#a04030", "#3c6c80", "#b89040", "#607050", "#8c8c8c", "#704860")
        hovercar(s, x + between(s, -5, 5), base - j * 25, mix(colour, "#5a3a20", 0.35), wreck=True, flip=bool(s.rng.random() < 0.5), w=w)


# ---------------------------------------------------------------- houses and the mosque
def villa(s, x, w, top, colour="#f0e4d0", trim="#c8a878", door_colour="#6a4428", tower=None, light="#ffc070", base=WALL):
    """A white house with arches, small windows and maybe a wind tower."""
    s.rect(x, top, w, base - top, colour, 0, texture="stone", amount=0.07)
    n = int(w / 14)
    for i in range(n):
        s.rect(x + i * w / n + 1, top - 8, w / n - 5, 8, colour, 2, texture="stone", amount=0.07)
    cornice(s, x, top, w, mix(colour, trim, 0.35), 10, 6)
    mid = (top + base) / 2
    if base - top > 90:
        s.rect(x, mid, w, 4, mix(colour, trim, 0.45), 8)
    k = int(w / 58)
    for i in range(k):
        cx = x + w * (i + 0.5) / k
        if base - top > 90:
            arch(s, cx - 11, top + 18, 22, mid - top - 26, mix("#28405c", light, 0.15), rim=trim, light=light if i % 2 else None)
            lattice(s, cx - 9, mid - 22, 18, 12, colour=door_colour, back=light, step=6, glow=0.3)
        if i == k // 2:
            arch(s, cx - 19, base - 58, 38, 58, "#3a2430", rim=trim, light=light)
            door(s, cx - 13, base - 38, 26, 38, door_colour, glow=light)
        else:
            arch(s, cx - 12, base - 46, 24, 34, mix("#28405c", light, 0.25), rim=trim, light=light if (i + int(x)) % 2 else None)
    if tower is not None:
        tx = x + tower
        s.rect(tx, top - 62, 40, 62, colour, 6, texture="stone", amount=0.08)
        for i in range(3):
            s.rect(tx + 5 + i * 11, top - 54, 7, 34, "#4c3830", -2); s.rect(tx + 5 + i * 11, top - 40, 7, 2, trim, 2)
        cornice(s, tx, top - 66, 40, mix(colour, trim, 0.4), 14, 5)
        for d in (0.2, 0.8):
            s.rect(tx - 5, top - 62 + 50 * d, 50, 2, door_colour, 12)


def wall_garden(s, x0, x1, top=WALL - 34, colour="#e8d8c0", flowers=("#e83c8c", "#f060b0", "#c82878")):
    """A garden wall with bougainvillea over it."""
    s.rect(x0, top, x1 - x0, WALL - top, colour, 2, texture="stone", amount=0.1)
    s.rect(x0 - 2, top - 4, x1 - x0 + 4, 5, mix(colour, "#c89868", 0.4), 10)
    at = x0
    while at < x1:
        s.rect(at, top - 8, 9, WALL - top + 8, mix(colour, "#ffffff", 0.2), 8, texture="stone", amount=0.08)
        at += 74
    for i in range(int((x1 - x0) / 95)):
        cx = x0 + 50 + i * 95 + between(s, -16, 16)
        bush(s, cx, top + 16, between(s, 44, 70), between(s, 24, 34), green="#5c8c3c", dark="#285030", depth=12, flowers=None)
        for _ in range(46):
            s.ellipse(cx + s.rng.normal(0, 15), top + 6 + s.rng.normal(0, 8), 1.7, 1.4, pick(s, *flowers), 20)


def mosque(s, x, w=360, colour="#f0e8dc", gold="#e0b850", light="#ffd090", glow="#60e8d0"):
    """Dome, two minarets and a hall with pointed arches. The roof of the hall is at 128."""
    top = 128
    cx = x + w / 2
    for r, y in ((62, top),):
        pts = [(cx + r * math.sin(a / 20 * math.pi - math.pi / 2) * (1 + 0.08 * math.sin(a / 20 * math.pi)), y - 12 - r * 1.05 * math.cos(a / 20 * math.pi - math.pi / 2) ** 0.8 if 0 < a < 20 else y - 12) for a in range(21)]
        s.rect(cx - r, y - 14, 2 * r, 16, mix(colour, gold, 0.2), -2, texture="stone", amount=0.06)
        s.poly(pts, mix(colour, "#c8d8dc", 0.3), 0, texture="stone", amount=0.05)
        for k in range(1, 8):
            u = k / 8 * 2 - 1
            s.line([(cx + u * r, y - 14), (cx + u * r * 0.72, y - 48), (cx, y - 12 - r * 1.05)], 1, mix(colour, gold, 0.55))
        s.poly([(cx - r, y - 14), *[(cx - r + r * 0.3 * i / 6, y - 14 - 46 * (i / 6) ** 0.55) for i in range(7)], (cx - r * 0.45, y - 14)], mix(colour, "#ffffff", 0.6), 0)
        s.rect(cx - 1, y - r - 34, 2, 24, gold, 4); s.ball(cx, y - r - 24, 3, gold, 4); s.ellipse(cx, y - r - 37, 4, 4, gold, 4); s.ellipse(cx + 1.6, y - r - 38, 3.2, 3.2, mix(colour, "#8090c0", 0.4), 4)
    s.rect(x, top, w, WALL - top, colour, 2, texture="stone", amount=0.06)
    cornice(s, x, top - 4, w, mix(colour, gold, 0.3), 14, 7)
    n = int(w / 46)
    for i in range(n):
        ax = x + w * (i + 0.5) / n - 15
        arch(s, ax, top + 18, 30, WALL - top - 18, "#30343c" if i != n // 2 else "#50301c", rim=mix(gold, colour, 0.35), light=light)
        lattice(s, ax + 6, top + 44, 18, 16, colour="#806040", back=light, step=6, glow=0.4)
        s.rect(ax + 3, top + 12, 24, 2, glow, light=glow, glow=0.6)
    for mx in (x - 14, x + w + 14):
        s.column(mx - 9, 40, 18, WALL - 40, mix(colour, "#ffffff", 0.1), 8, texture="stone", amount=0.05)
        for y in (64, 128):
            s.rect(mx - 14, y, 28, 5, mix(colour, gold, 0.3), 24); s.rect(mx - 12, y + 5, 24, 3, mix(colour, "#000000", 0.2), 18)
            s.rect(mx - 13, y - 7, 26, 1.5, gold, 24)
            s.rect(mx - 10, y + 9, 20, 1.6, glow, light=glow, glow=1.0)
        s.column(mx - 6, 18, 12, 26, colour, 8)
        s.poly([(mx - 9, 20), (mx, 0), (mx + 9, 20)], mix(colour, gold, 0.5), 10)


def wind_sock(s, x, base, h=70):
    s.rect(x - 1, base - h, 2.4, h, "#c8c8c8", 14)
    for i in range(5):
        s.poly([(x + i * 8, base - h + i), (x + 8 + i * 8, base - h + 1 + i), (x + 8 + i * 8, base - h + 10 - i * 0.4), (x + i * 8, base - h + 12 - i * 0.4)], ("#ff6030", "#f8f0e0")[i % 2], 14)
