"""Mission 4: the desert of Jebel Ali. Heat, mirrors, pipelines and the cranes of the port on the horizon."""
import art
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "desert", 3840
KEY = dict(key="#fff4d4", ambient="#a87858", shadow=0.5, bloom=0.35, edge=0.32)


def far():
    if art.pictures(NAME):
        return art.far(NAME, [225, 253], base=178, scale=0.5, sun=(0, 400, 110), same=True)
    s = Scene(2240, 288, 51, opaque=True)
    sky(s, [(0, "#3c88c0"), (0.45, "#88c0d0"), (0.8, "#f4e0b0"), (1, "#fce8b8")], 206, clouds=("#fff8e8", "#e0d0b8"), cloud=0.33, seed=20, sun=(1300, 72, 16, "#fffce0", 0.8), stretch=8)
    r = s.rng
    for i in range(20):                                # the port, blue with distance
        x = 80 + i * 108 + r.uniform(-24, 24)
        crane(s, x, 172, r.uniform(48, 74), mix("#88a4ac", "#d0a890", r.uniform(0, 0.6)))
        for k in range(int(r.integers(3, 8))):
            s.rect(x - 40 + k * 13, 172 - 5 * (1 + k % 3), 12, 5 * (1 + k % 3), mix(pick(s, "#c08468", "#80a0a0", "#c0b080"), "#f0e0c0", 0.25), 1)
    for x in (420, 1130, 1830):                        # chimneys of the power station
        for k in range(4):
            s.column(x + k * 15, 112, 6, 60, "#c0b49c", 1); s.rect(x + k * 15, 118, 6, 4, "#d08070", 1); s.rect(x + k * 15 + 2, 110, 2, 2, "#ff5040", light="#ff5040", glow=0.8)
        s.rect(x - 12, 152, 84, 20, "#b8ac94", 1)
    haze(s, 130, 224, "#fce8c0", 0.42)
    dune_line(s, 172, 9, 61, "#f0cc90", "#d0a070", 260)
    haze(s, 190, 260, "#fce0b0", 0.25)
    dune_line(s, 184, 12, 62, "#e8bc78", "#bc8450", 210)
    dune_line(s, 200, 11, 63, "#e0ac64", "#a86c3c", 170)
    dune_line(s, 222, 8, 64, "#d8a05c", "#985c34", 150)
    flyers(s, 14, 60, 90, ("#ffffff", "#ffe0a0", "#fff0d0"))
    return finish_far(s, 0.4)


def main():
    s = Scene(WIDTH, 288, 53)
    # 0-620 the end of the motorway, half below the sand
    dune(s, -80, 300, 150); dune(s, 210, 620, 128, lean=0.45)
    s.rect(90, 70, 7, 146, "#a8a8a4", 12); s.rect(330, 70, 7, 146, "#a8a8a4", 12); truss(s, 84, 60, 260, 12, "#b0b0ac", 14)
    s.rect(110, 72, 208, 48, "#1c6448", 18, radius=3, texture="streaks", amount=0.15); neon(s, 113, 75, 202, 42, "#d8f0e0", glow=0.1)
    s.text(214, 80, "جبل علي", 17, "#ffffff", anchor="mt"); s.text(214, 102, "JEBEL ALI   12 KM", 12, "#ffffff", anchor="mt")
    hovercar(s, 400, WALL + 14, "#a89880", wreck=True); holes(s, 112, 74, 140, 118, 5); holes(s, 288, 74, 312, 118, 4)
    # 600-1300 the field of mirrors
    x = art.stand(s, "mirrors", 606, WALL + 4, 0.56)
    x = art.stand(s, "solar", x + 6, WALL + 4, 0.56)
    x = art.stand(s, "mirrors", x + 6, WALL + 4, 0.56, mirror=True)
    x = art.stand(s, "solar", x + 6, WALL + 4, 0.56, mirror=True)
    solar(s, x + 8, WALL + 4, 112, 58)
    slab(s, 700, 168, 150, "#a8a498", glow="#60e0ff"); slab(s, 960, 168, 170, "#a8a498", glow="#60e0ff"); s.rect(708, 176, 4, 36, "#807868", 12); s.rect(838, 176, 4, 36, "#807868", 12); s.rect(968, 176, 4, 36, "#807868", 12); s.rect(1118, 176, 4, 36, "#807868", 12)
    generator(s, 880, WALL + 12, "#c0b090", "#60e0ff"); crate(s, 1160, WALL + 12, 24, "#a08c5c")
    # 1300-1960 tanks and pipes
    dune(s, 1240, 1500, 160)
    art.stand(s, "wreck", 1230, WALL + 4, 0.56)
    x = art.stand(s, "store", 1470, WALL + 4, 0.56)
    art.stand(s, "depot", x - 60, WALL + 4, 0.56)
    slab(s, 1360, 104, 220, "#908878", rail="#c8b890"); slab(s, 1590, 124, 110, "#908878"); slab(s, 1790, 96, 110, "#908878", rail="#c8b890")
    pipeline(s, 1290, 2500, 162, 8, "#d0a060", 26, legs=140)
    pipeline(s, 1290, 2140, 186, 5, "#a8b0a8", 24, band="#2c7890")
    sign(s, 1744, 110, "خطر", 13, light="#ffb020", back="#281410", anchor="m", depth=22, second="DANGER", second_light="#ff5030", frame="#ffb020")
    drum(s, 1700, WALL + 14); drum(s, 1719, WALL + 14, "#3c6c80"); drum(s, 1930, WALL + 14, "#c09030")
    # 1960-2620 a camp below the dunes
    dune(s, 1960, 2360, 118, lean=0.35); dune(s, 2300, 2680, 140)
    pipeline(s, 1950, 2480, 162, 8, "#d0a060", 26, legs=140)
    art.stand(s, "tents", 2050, WALL + 5, 0.56); art.stand(s, "wreck", 2250, WALL + 5, 0.56, mirror=True); art.stand(s, "tents", 2520, WALL + 5, 0.5, mirror=True)
    palms(s, [(1932, 100, 8), (2060, 92, 10), (2430, 108, -12), (2450, 84, 12), (2650, 96, 8)], base=WALL + 6, green="#6c8c3c", dark="#38502c")
    antenna(s, 2388, WALL + 4, 96); banner(s, 2224, 150, 30, 46); sandbags(s, 2380, WALL + 14, 5, 3); sandbags(s, 1990, WALL + 14, 4, 3)
    crate(s, 2210, WALL + 14, 24); crate(s, 2236, WALL + 14, 24); crate(s, 2222, WALL - 10, 22)
    # 2680-3260 the old fort
    x = art.stand(s, "castle", 2690, WALL + 4, 0.6)
    x = art.stand(s, "fort", x - 6, WALL + 4, 0.6)
    x = art.stand(s, "tents", x - 2, WALL + 4, 0.6)
    art.stand(s, "castle", x - 40, WALL + 4, 0.6, mirror=True)
    slab(s, 2780, 160, 110, "#a0784c", 6); slab(s, 3020, 160, 120, "#a0784c", 6)
    holes(s, 2710, 120, 3200, 200, 26); rubble(s, 2890, WALL + 14, 70, 28, ("#d0a878", "#a88058", "#e0c090"))
    # 3260-3840 open sand; the bones of a machine, and what made them
    dune(s, 3220, 3560, 146); dune(s, 3470, 3920, 126, lean=0.4)
    for i in range(6):
        x = 3420 + i * 30
        s.line([(x, WALL + 4), (x - 10, WALL - 34 + abs(i - 2) * 5), (x + 6, WALL - 62 + abs(i - 2) * 9), (x + 24, WALL - 66 + abs(i - 2) * 9)], 5, "#b0a898", 10, texture="grain", amount=0.2)
    s.line([(3400, WALL - 8), (3590, WALL - 4)], 6, "#8c8478", 8, texture="grain", amount=0.2)
    sand(s, 0, WIDTH, "#e0b070", "#a86c3c")
    for x in range(0, WIDTH, 260):
        s.ellipse(x + between(s, 0, 200), WALL + 3, between(s, 40, 90), 5, "#e4b878", 4, texture="stone", amount=0.1)
    for i in range(90):
        x, y = between(s, 0, WIDTH), between(s, 214, 284)
        s.ellipse(x, y, between(s, 1, 3.4), between(s, 0.8, 2), pick(s, "#a88058", "#c8a070", "#8c6848"), 20)
    soot(s, 450, 236, 80, 22, 0.4); soot(s, 3650, 240, 90, 24, 0.35)
    return s


PLATFORMS = [(700, 850, 168), (960, 1130, 168), (1360, 1580, 104), (1590, 1700, 128), (1790, 1900, 96), (1290, 1960, 160), (1960, 2480, 160), (2780, 2890, 160), (3020, 3140, 160)]
