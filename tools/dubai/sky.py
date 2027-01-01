"""What lies far behind: sky, clouds and skylines."""
import math

import numpy as np

from paint import Scene, blur, fractal, mix, rgb


def T(y):
    """Where a height of the drawing goes: behind the map only the rows from 64 to 210 are seen, with the horizon at 190."""
    return 196 + (y - 240) * 0.6


def sky(s, stops, horizon, clouds=None, cloud=0.5, stars=0, seed=3, sun=None, stretch=5.0):
    """stops: (height 0..1 between top and horizon, colour). sun: (x, y, radius, colour, strength of the glow)."""
    horizon = T(horizon)
    y = np.clip((np.arange(s.h) - 34) / (horizon - 34), 0, 1)
    c = np.stack([np.interp(y, [p for p, _ in stops], [rgb(q)[i] for _, q in stops]) for i in range(3)], 1).astype(np.float32)
    s.colour[:] = c[:, None, :]
    if stars:
        for _ in range(stars):
            x, yy = int(s.rng.integers(s.w)), int(s.rng.integers(int(horizon * 0.7)))
            s.colour[yy, x] = mix(s.colour[yy, x], "#ffffff", s.rng.uniform(0.3, 1))
    if sun:
        x, yy, r, colour, strength = sun
        yy = T(yy)
        gy, gx = np.mgrid[0:s.h, 0:s.w]
        d = np.sqrt((gx - x) ** 2 + (gy - yy) ** 2)
        s.colour += (np.exp(-d / (r * 3.2)) * strength)[..., None] * rgb(colour)
        disc = np.clip(r - d, 0, 1)[..., None]
        s.colour[:] = s.colour * (1 - disc) + rgb(mix(colour, "#ffffff", 0.55)) * disc
    if clouds:
        f = fractal(s.h, s.w, 44, seed, 5, stretch)
        low = np.clip((np.arange(s.h) / horizon), 0, 1)[:, None]
        a = np.clip((f - (1 - cloud) + 0.12 * low) * 5.5, 0, 1)
        above = f[np.maximum(np.arange(s.h) - 4, 0)][:, np.maximum(np.arange(s.w) - 3, 0)]
        lit = np.clip((f - above) * 9 + 0.5, 0, 1)[..., None]
        body = rgb(clouds[0]) * lit + rgb(clouds[1]) * (1 - lit)
        s.colour[:] = s.colour * (1 - a[..., None] * 0.85) + body * a[..., None] * 0.85


def tower(s, x, base, w, h, colour, haze, lit="#ffd890", share=0.35, kind="flat", shine=0.25, step=(4, 5)):
    """A far tower in the colour of the air, with windows as single pixels."""
    base, h, w = T(base), h * 0.62, w * 0.85
    top = base - h
    n = 24
    if kind == "twist":
        for j in range(int(h / 3)):
            t = j / (h / 3)
            off = math.sin(t * 2.6) * w * 0.32
            ww = w * (0.72 + 0.28 * abs(math.cos(t * 3.0)))
            s.rect(x + w / 2 - ww / 2 + off, base - (j + 1) * 3, ww, 3, mix(colour, "#ffffff", 0.16 * (1 + math.sin(t * 9)) / 2), 1)
            s.rect(x + w / 2 - ww / 2 + off, base - (j + 1) * 3, ww, 1, mix(colour, "#000000", 0.18))
    elif kind == "round":
        s.column(x, top, w, h, colour, 1, bulge=2)
        s.ellipse(x + w / 2, top, w / 2, w * 0.22, mix(colour, "#ffffff", 0.12), 1)
    elif kind == "sail":
        s.poly([(x, base), (x + w * 0.1, top), *[(x + w * 0.1 + w * 0.9 * math.sin(i / n * math.pi / 2), top + h * (1 - math.cos(i / n * math.pi / 2))) for i in range(n + 1)], (x + w, base)], colour, 1)
        s.rect(x + w * 0.06, top - h * 0.16, 1.4, h * 1.16, mix(colour, "#ffffff", 0.3), 2)
    elif kind == "crown":
        s.rect(x, top + w * 0.7, w, h - w * 0.7, colour, 1)
        s.poly([(x, top + w * 0.7), (x + w / 2, top), (x + w, top + w * 0.7)], mix(colour, "#ffffff", 0.08), 1)
        s.rect(x + w / 2 - 0.6, top - w * 0.6, 1.4, w * 0.6, mix(colour, "#ffffff", 0.2), 1)
    elif kind == "slant":
        s.poly([(x, base), (x, top + w * 0.9), (x + w, top), (x + w, base)], colour, 1)
    elif kind == "steps":
        s.rect(x, top + h * 0.3, w, h * 0.7, colour, 1)
        s.rect(x + w * 0.15, top + h * 0.12, w * 0.7, h * 0.2, colour, 1)
        s.rect(x + w * 0.32, top, w * 0.36, h * 0.14, colour, 1)
        s.rect(x + w / 2 - 0.6, top - h * 0.12, 1.4, h * 0.12, colour, 1)
    else:
        s.rect(x, top, w, h, colour, 1)
        s.rect(x + w * 0.2, top - 4, w * 0.35, 4, mix(colour, "#000000", 0.1), 1)
    if kind not in ("twist", "sail"):
        s.rect(x + 1, top + (w * 0.9 if kind in ("crown", "slant") else h * 0.3 if kind == "steps" else 1), max(w * 0.16, 1), h, mix(colour, "#ffffff", shine), 1)
        s.rect(x + w * 0.72, top + (w * 0.9 if kind in ("crown", "slant") else h * 0.3 if kind == "steps" else 1), w * 0.28, h, mix(colour, "#000000", 0.16), 1)
    sx, sy = step
    for j in range(int((h - 8) / sy)):
        yy = base - 4 - j * sy
        off = math.sin(j * sy / h * 2.6) * w * 0.32 if kind == "twist" else 0
        for i in range(int((w - 3) / sx)):
            if s.rng.random() < share:
                xx = x + 2 + i * sx + off
                if s.solid[max(int(yy), 0), min(max(int(xx), 0), s.w - 1)] and (kind != "sail" or xx < x + w * 0.1 + w * 0.8 * math.sin(math.acos(max(0, 1 - (yy - top) / h)))):
                    if kind == "crown" and yy < top + w * 0.75 or kind == "slant" and yy < top + w * 0.95 or kind == "steps" and yy < top + h * 0.32:
                        continue
                    c = mix(lit, haze, s.rng.uniform(0, 0.5))
                    s.rect(xx, yy, 2 if sx > 3 else 1, 1 if sy < 5 else 2, c, light=c, glow=0.3)


def spire(s, x, base, h, colour, haze, lit="#ffe0a0", glow="#60e0ff", rings=True):
    """The tallest tower: tubes that end one after another on the way up, around a needle."""
    base, h = T(base), h * 0.62
    tubes = [(-0.115, 0.36), (0.115, 0.42), (-0.085, 0.52), (0.085, 0.60), (-0.055, 0.68), (0.055, 0.75), (-0.028, 0.83), (0.028, 0.88), (0, 0.93)]
    for off, top in tubes:
        w = h * (0.062 if abs(off) > 0.05 else 0.05)
        s.column(x + off * h - w / 2, base - h * top, w, h * top, mix(colour, haze, 0.25 * abs(off) / 0.115), 2, bulge=2, metal=0.35)
        s.ellipse(x + off * h, base - h * top, w / 2, 1.5, mix(colour, "#ffffff", 0.4), 3)
        for j in range(int(h * top / 6)):
            yy = base - 3 - j * 6
            s.rect(x + off * h - w / 2, yy, w, 1, mix(colour, "#000000", 0.22))
            if s.rng.random() < 0.55:
                s.rect(x + off * h - w / 2 + 1 + s.rng.integers(max(int(w) - 3, 1)), yy - 3, 2, 1, lit, light=lit, glow=0.45)
    s.poly([(x - 2.4, base - h * 0.92), (x + 2.4, base - h * 0.92), (x + 0.6, base - h * 1.12), (x - 0.6, base - h * 1.12)], mix(colour, "#ffffff", 0.35), 3)
    s.rect(x - 1, base - h * 1.13, 2, 2, "#ff4040", light="#ff5050", glow=1.4)
    if rings:
        for t, r in ((0.46, 0.2), (0.7, 0.14)):
            pts = [(x + math.cos(a / 20 * math.pi) * h * r, base - h * t + math.sin(a / 20 * math.pi) * h * 0.028) for a in range(21)]
            s.line(pts, 2.4, mix(colour, "#ffffff", 0.2), 5)
            s.line([(a, b + 1.6) for a, b in pts], 1.2, glow, 5, light=glow, glow=1.0)


def flyers(s, count, y0, y1, colours=("#ffe080", "#ff6040", "#60e0ff")):
    """Air traffic: short trails of light in lanes."""
    for _ in range(count):
        x, y = s.rng.uniform(0, s.w), s.rng.choice(np.linspace(T(y0), T(y1), 4)) + s.rng.uniform(-1.5, 1.5)
        c = colours[int(s.rng.integers(len(colours)))]
        n = s.rng.uniform(3, 12)
        s.rect(x, y, n, 1, c, light=c, glow=0.35)
        s.rect(x + n, y - 1, 3, 2, mix(c, "#ffffff", 0.5), light=c, glow=0.9)


def haze(s, y0, y1, colour, strength=0.6):
    """Air over the feet of what is there already."""
    y0, y1 = T(y0), T(y1)
    y = np.clip((np.arange(s.h) - y0) / max(y1 - y0, 1), 0, 1)[:, None, None] * strength
    s.colour[:] = s.colour * (1 - y) + rgb(colour) * y
    s.light *= 1 - y * 0.6


def water(s, y0, colour, bright, seed=9, reflect=0.5, sky_line=None):
    """Water from y0 down: what stands above it, upside down and torn into lines."""
    y0 = int(T(y0))
    h = s.h - y0
    if h <= 0:
        return
    src = np.clip(y0 - 1 - (np.arange(h) * 1.3).astype(int), 0, s.h - 1)
    wave = fractal(h, s.w, 5, seed, 3, 7.0)
    shift = ((wave - 0.5) * (8 + np.arange(h)[:, None] * 0.3)).astype(int)
    cols = np.clip(np.arange(s.w)[None, :] + shift, 0, s.w - 1)
    mirrored = (s.colour + s.light)[src[:, None], cols]
    t = np.linspace(reflect, reflect * 0.5, h)[:, None, None]
    out = mirrored * t + rgb(colour) * (1 - t)
    out += (np.clip(wave - 0.62, 0, 1) * 3.2)[..., None] * rgb(bright) * 0.4
    s.colour[y0:] = out
    s.light[y0:] = 0
    s.solid[y0:] = True
    s.depth[y0:] = 0


def finish_far(s, bloom=0.7):
    halo = blur(s.light, 2) * 0.6 + blur(s.light, 7) * 0.7
    out = s.colour + s.light + halo * bloom
    return np.clip(out / (1 + np.maximum(out - 0.85, 0) * 0.6), 0, 1)
