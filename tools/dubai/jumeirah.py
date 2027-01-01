"""Mission 6, first part: Jumeirah Road at sunrise. White houses, the mosque, the beach; the sail grows on the horizon."""
import art
import math
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "jumeirah", 3840
KEY = dict(key="#ffe4d0", ambient="#8c7cac", shadow=0.52, bloom=0.5, edge=0.3)


def sail(s, x, base, h, colour="#f4ece8", dark="#8898c0", glow="#60e0ff"):
    """The hotel like a sail, for the far picture."""
    w, n = h * 0.42, 24
    curve = [(x + w * math.sin(i / n * math.pi / 2) ** 0.9, base - h + h * (1 - math.cos(i / n * math.pi / 2))) for i in range(n + 1)]
    s.poly([(x, base), (x, base - h), *curve], colour, 2)
    s.poly([(x, base), (x, base - h), *[(x + (a - x) * 0.42, b) for a, b in curve]], mix(colour, dark, 0.45), 2)
    for i in range(1, 9):
        y = base - h * i / 9.5
        ww = w * math.sin(math.acos(max(0, 1 - (y - base + h) / h))) ** 0.9
        s.rect(x + ww * 0.42, y, ww * 0.56, 1, mix(colour, dark, 0.5))
        s.rect(x + 2, y + 2, ww * 0.36, 2, "#ffe0a0", light="#ffc880", glow=0.4)
    s.rect(x - 2, base - h * 1.16, 2, h * 1.16, mix(colour, "#ffffff", 0.4), 3)
    s.line([(x, base - h * 1.02), (x + w * 0.5, base - h * 0.80)], 1.2, mix(colour, "#ffffff", 0.4), 3)
    s.ellipse(x + w * 0.62, base - h * 0.80, w * 0.2, 1.8, mix(colour, "#ffffff", 0.5), 4)
    s.rect(x - 2.6, base - h * 1.17, 3, 3, glow, light=glow, glow=1.4)


def far():
    if art.pictures(NAME):
        return art.far(NAME, [306, 285], scale=0.5, same=True)
    s = Scene(2240, 288, 71, opaque=True)
    sky(s, [(0, "#5c6cb4"), (0.35, "#b48cb8"), (0.7, "#ffb498"), (1, "#ffe4b0")], 232, clouds=("#ffe0d0", "#a87ca8"), cloud=0.5, seed=33, sun=(1250, 206, 20, "#fff0b0", 0.8))
    r = s.rng
    x = -10
    while x < s.w:                                     # low houses and palms along the shore, towers far behind
        w = r.uniform(14, 26)
        if r.random() < 0.6 and not 1320 < x < 1760:
            tower(s, x, 236, w, r.uniform(30, 90), mix("#c898b0", "#e8b0a0", r.uniform(0, 1)), "#f8d0b0", share=0.08, kind=pick(s, "flat", "crown", "round", "steps"), step=(4, 5))
        x += w + r.uniform(0, 20)
    haze(s, 160, 238, "#ffd0b0", 0.55)
    sail(s, 1560, T(240), 112)
    sail(s, 330, T(240), 46)
    for i in range(30):
        x, k, y = r.uniform(0, s.w), r.uniform(0.6, 1.2), T(243)
        s.poly([(x, y), (x, y - 16 * k), (x + 7 * k, y)], "#fff4e8", 3); s.rect(x - 4 * k, y, 12 * k, 2, "#c09890", 3)
    water(s, 243, "#5c84b0", "#ffe8c0", reflect=0.7)
    flyers(s, 24, 60, 110, ("#ffffff", "#ffe0a0", "#ff9080"))
    return finish_far(s, 0.6)


def main():
    s = Scene(WIDTH, 288, 73)
    # 0-900 villas behind garden walls
    wall_garden(s, -10, 40)
    x = art.stand(s, "villa", 36, WALL, 0.6)
    x = art.stand(s, "terrace", x + 60, WALL, 0.56)
    x = art.stand(s, "villa", x + 80, WALL, 0.6, mirror=True)
    slab(s, 60, 160, 170, "#e0d0b8", 6, rail="#c8a878"); slab(s, 640, 160, 190, "#e0d0b8", 6, rail="#80a8b0")
    palms(s, [(300, 116, 10), (574, 124, -10), (886, 118, 12)], green="#6c9448", dark="#34583c")
    hovercar(s, 400, WALL + 14, "#f0e8e0", glow="#ffb0d0"); lamp(s, 860, 108, "#c8c0b8", "#ffe0b0", both=True)
    # 900-1420 the mosque
    s.rect(900, WALL - 20, 580, 22, "#e8dccc", 2, texture="stone", amount=0.08); s.rect(898, WALL - 24, 584, 5, "#f8f0e0", 10)
    art.stand(s, "mosque", 1180, WALL, 0.58)
    slab(s, 1000, 144, 140, "#f0e4d4", 6, glow="#60e8d0"); slab(s, 1330, 144, 120, "#f0e4d4", 6, glow="#60e8d0")
    palms(s, [(940, 100, -10), (1456, 104, 12)], green="#6c9448", dark="#34583c")
    for x in (918, 1434):
        planter(s, x, 46, colour="#e8dccc", glow="#60e8d0", flowers=("#ff70b0", "#fff0f0"))
    # 1500-2120 the shops of the road
    x = art.stand(s, "shops", 1500, WALL, 0.56)
    x = art.stand(s, "ice", x + 4, WALL, 0.56)
    x = art.stand(s, "shops", x + 4, WALL, 0.56, mirror=True)
    for x, w, cloth in ((1506, 140, ("#d87848", "#fff0dc")), (1712, 140, ("#d85888", "#fff0f0")), (1918, 140, ("#4888a8", "#f0f4f0"))):
        awning(s, x, 152, w, cloth, 12)
    post(s, 1992, 160, WALL + 6, 4, "#e8dccc"); post(s, 2050, 160, WALL + 6, 4, "#e8dccc")      # the last one stands on its own
    for x in (1530, 1744, 1950):
        planter(s, x, 50, colour="#d8c8b8", flowers=("#ff5090", "#ffd040", "#ffffff"))
    # 2120-2760 the beach
    art.stand(s, "beach", 2136, WALL + 2, 0.56, mirror=True)
    slab(s, 2190, 120, 116, "#c88850", 6)
    for x, c in ((2370, ("#e86050", "#fff0dc")), (2460, ("#40a0b0", "#fff0dc")), (2640, ("#e8a040", "#fff0dc"))):
        parasol(s, x, WALL + 8, c)
    palms(s, [(2540, 116, 12), (2572, 90, -8), (2740, 120, -14)], green="#6c9448", dark="#34583c")
    slab(s, 2400, 160, 150, "#d0a070", glow="#ffb0d0"); slab(s, 2600, 128, 130, "#d0a070", glow="#ffb0d0")
    for x in (2420, 2530, 2620, 2710):
        y = 168 if x < 2560 else 136
        s.ellipse(x, y + 4, 7, 2.5, "#ffb0d0", 22, light="#ff90c0", glow=1.2)
    s.poly([(2340, WALL + 10), (2346, WALL - 26), (2356, WALL - 26), (2362, WALL + 10)], "#f8f0e0", 18); s.poly([(2349, WALL + 6), (2350, WALL - 24), (2353, WALL - 24), (2354, WALL + 6)], "#40a0b0", 18)      # a board
    kiosk(s, 2660, WALL + 10, 60, "#f0e8dc", "#ff8050", "عصير", "JUICE")
    # 2760-3300 villas taken as a camp
    x = art.stand(s, "camp", 2784, WALL, 0.6)
    art.stand(s, "villa", x + 6, WALL, 0.6)
    slab(s, 2810, 160, 220, "#c8b8a0", 6, rail="#806850"); slab(s, 3110, 160, 170, "#c8b8a0", 6)
    sandbags(s, 2780, WALL + 14, 5, 3); sandbags(s, 3050, WALL + 14, 5, 3); crate(s, 3290, WALL + 12, 24); crate(s, 3316, WALL + 12, 20); holes(s, 2800, 110, 3290, 200, 34); soot(s, 2960, 130, 60, 40, 0.5)
    # 3330-3840 the bridge to the hotel begins
    railing(s, 3340, 3840, colour="#f0e4d4", glow="#60e8ff", glass="#a8c8dc")
    for x in (3400, 3560, 3720):
        lamp(s, x, 100, "#f0e8e0", "#60e8ff", both=True)
    art.stand(s, "gate", 3328, WALL, 0.6)
    ground(s, 0, WIDTH, "#c8b4a4", kerb="#a08c80", low="#685c68", glow="#ffb080", tile=56)
    for y in range(WALL, WALL + 54, 2):                                                       # sand has blown over the beach's part, its edges are not straight
        k = y - WALL
        left = 2120 - round(26 * math.sin(k * 0.10 + 0.6) + 9 * math.sin(k * 0.33) + between(s, -3, 3))
        right = 2752 + round(28 * math.sin(k * 0.09 + 2.2) + 9 * math.sin(k * 0.31 + 1) + between(s, -3, 3))
        s.rect(left, y, right - left, 2, "#e8c898", None, texture="stone", amount=0.12)
    for i in range(160):
        x, y = between(s, 2110, 2760), between(s, WALL + 2, 262)
        n = between(s, 8, 30)
        s.line([(x, y), (x + n / 2, y - 1.4), (x + n, y)], 1, mix("#e8c898", pick(s, "#fff4d8", "#b08860"), 0.5))
    soot(s, 3120, 238, 90, 22, 0.45); rubble(s, 3070, WALL + 14, 60, 22, ("#e8dccc", "#b8a898", "#d0c0b0")); cracks(s, 2760, 3340, 16)
    return s


PLATFORMS = [(60, 230, 160), (640, 830, 160), (1000, 1140, 144), (1330, 1450, 144), (1506, 1646, 152), (1712, 1852, 152), (1918, 2058, 152), (2190, 2306, 120), (2400, 2550, 160), (2600, 2730, 128), (2810, 3030, 160), (3110, 3280, 160)]
