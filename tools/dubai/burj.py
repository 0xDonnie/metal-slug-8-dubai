"""Mission 6, second part: the Burj Al Arab in a storm before dawn. Bridge, hall of gold, and the pad high above the sea."""
from jumeirah import sail
import art
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "burj", 2560
KEY = dict(key="#d8dcf0", ambient="#40487c", shadow=0.6, bloom=0.75, edge=0.36)


def bolt(s, x, y0, y1, colour="#d8e8ff"):
    pts, xx = [(x, y0)], x
    for i in range(1, 12):
        xx += s.rng.uniform(-9, 9)
        pts.append((xx, y0 + (y1 - y0) * i / 11))
    s.line(pts, 1.4, colour, light=colour, glow=1.4)
    a = pts[5]
    s.line([a, (a[0] + 12, a[1] + 14), (a[0] + 16, a[1] + 30), (a[0] + 26, a[1] + 40)], 1, colour, light=colour, glow=1.0)


def far():
    if art.pictures(NAME):
        return art.far(NAME, 306, scale=0.5, width=1920)
    s = Scene(1920, 288, 81, opaque=True)
    sky(s, [(0, "#0c1030"), (0.4, "#1c2c5c"), (0.8, "#3c5c8c"), (1, "#a080a8")], 236, clouds=("#4c5c90", "#10142c"), cloud=0.62, seed=44, stars=60, stretch=4)
    for x in (260, 900, 1420, 1700):
        bolt(s, x, 50, 180)
    r, x = s.rng, -10
    while x < s.w:                                     # the coast with its lights
        w = r.uniform(12, 24)
        tower(s, x, 238, w, r.uniform(20, 84), mix("#1c2850", "#2c3868", r.uniform(0, 1)), "#5c6c9c", lit="#ffe0a0", share=0.4, kind=pick(s, "flat", "crown", "round", "steps", "slant"), shine=0.08, step=(3, 5))
        x += w + r.uniform(0, 14)
    spire(s, 640, 240, 150, "#4c5c94", "#6c74a4"); spire(s, 1560, 240, 130, "#4c5c94", "#6c74a4")
    haze(s, 180, 240, "#5c70a0", 0.4)
    water(s, 241, "#142850", "#a0c8ff", reflect=0.7)
    flyers(s, 50, 60, 130, ("#ff6060", "#60e0ff", "#ffe080"))
    return finish_far(s, 0.9)


def main():
    s = Scene(WIDTH, 288, 83)
    # 0-760 the bridge over the sea
    railing(s, 0, 780, colour="#c0c8dc", glow="#60e8ff", glass="#304c78")
    for x in (80, 250, 420, 590):
        lamp(s, x, 100, "#a0a8c0", "#80f0ff", both=True)
    for x in (165, 335, 505):
        s.poly([(x - 16, WALL + 4), (x, 96), (x + 16, WALL + 4)], "#d8dcec", 8, texture="grain", amount=0.05); s.poly([(x - 9, WALL + 4), (x, 116), (x + 9, WALL + 4)], "#304468", 4, light="#304888", glow=0.6)
        s.rect(x - 0.7, 104, 1.6, 100, "#60e8ff", 9, light="#60e8ff", glow=0.9)
    hovercar(s, 100, WALL + 14, "#e0e0f0", wreck=True); barrier(s, 360, WALL + 14); barrier(s, 410, WALL + 14); sandbags(s, 640, WALL + 14, 5, 3)
    slab(s, 200, 160, 150, "#b0b8d0", glow="#60e8ff"); slab(s, 480, 160, 150, "#b0b8d0", glow="#60e8ff")
    palms(s, [(700, 108, 10)], green="#3c7060", dark="#183040", lights="#60e8ff")
    # 760-1400 the foot of the sail: white ribs over blue glass
    art.stand(s, "sail", 756, WALL, 0.6)
    slab(s, 840, 160, 130, "#d8b860", glow="#ffe0a0"); slab(s, 1200, 160, 150, "#d8b860", glow="#ffe0a0")
    # 1400-2280 the hall: gold columns and balconies in the colours of the sea
    x = art.stand(s, "atrium", 1400, WALL, 0.61, grade=(0.94, 0.94, 1.0))
    art.stand(s, "atrium", x, WALL, 0.61, grade=(0.94, 0.94, 1.0))
    s.column(1388, 0, 26, WALL + 4, "#e8bc50", 10, bulge=14, metal=0.8)
    slab(s, 1620, 160, 110, "#d8b050", glow="#60e8ff"); slab(s, 1960, 160, 110, "#d8b050", glow="#60e8ff"); slab(s, 1780, 112, 130, "#d8b050", glow="#60e8ff", rail="#f0d890")
    # 2280-2560 the lift to the top
    art.stand(s, "lift", 2280, WALL, 0.44); s.column(2280, 0, 20, WALL + 4, "#e8bc50", 8, bulge=12, metal=0.8)
    s.text(2413, 98, "^ 210 M", 9, "#e0fcff", anchor="mm", light="#60e8ff", depth=2)
    s.column(2544, 0, 26, WALL + 4, "#e8bc50", 10, bulge=14, metal=0.8)
    ground(s, 0, 800, "#8890ac", kerb="#5c6480", low="#1c2444", glow="#60e8ff")
    marble(s, 800, WIDTH, "#c8c4cc", "#6c6488", "#e8c060")
    for x in range(60, 780, 170):
        s.add_light(x, 232, 60, 20, "#80f0ff", 0.4)
    for x in range(1400, WIDTH, 170):
        s.add_light(x + 90, 236, 70, 22, "#ffd070", 0.5)
    soot(s, 340, 238, 90, 22, 0.5); soot(s, 1300, 238, 90, 22, 0.4); cracks(s, 0, 780, 14)
    return s


PLATFORMS = [(200, 350, 160), (480, 630, 160), (840, 970, 160), (990, 1170, 152), (1200, 1350, 160), (1620, 1730, 160), (1960, 2070, 160), (1780, 1910, 112)]
