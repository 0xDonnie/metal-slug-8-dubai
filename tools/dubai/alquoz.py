"""Mission 5: Al Quoz. Workshops, painted walls and scrap under a dusty sun."""
import art
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "alquoz", 3840
KEY = dict(key="#ffe0b0", ambient="#705c78", shadow=0.6, bloom=0.5, edge=0.34)


def works(s, x, base, w, h, colour):
    """A far factory hall with chimneys."""
    s.rect(x, base - h, w, h, colour, 1)
    n = max(int(w / 18), 1)
    for i in range(n):
        s.poly([(x + i * w / n, base - h), (x + i * w / n, base - h - 9), (x + (i + 1) * w / n, base - h)], mix(colour, "#ffffff", 0.1), 1)
    for i in range(int(w / 12)):
        if s.rng.random() < 0.4:
            s.rect(x + 4 + i * 12, base - h * 0.55, 5, 3, "#ffd890", light="#ffc070", glow=0.5)


def far():
    if art.pictures(NAME):
        return art.far(NAME, 340, scale=0.48)
    s = Scene(2240, 288, 61, opaque=True)
    sky(s, [(0, "#8c6c6c"), (0.4, "#d89868"), (0.75, "#f8cc88"), (1, "#ffe0a0")], 226, clouds=("#ffd8a0", "#a87868"), cloud=0.5, seed=24, sun=(820, 120, 22, "#fff0b8", 0.7), stretch=6)
    r, x = s.rng, -10
    while x < s.w:                                     # the towers of the new town, pale in the dust
        w = r.uniform(12, 26)
        tower(s, x, 232, w, r.uniform(40, 150), mix("#d8a078", "#e8bc90", r.uniform(0, 1)), "#f8d8a0", share=0.05, kind=pick(s, "flat", "crown", "slant", "round", "steps"), shine=0.12, step=(4, 5))
        x += w + r.uniform(0, 26)
    spire(s, 1480, 236, 196, "#e0b088", "#f0c898", rings=False)
    haze(s, 120, 232, "#f8d090", 0.5)
    x = -20
    while x < s.w:
        w = r.uniform(50, 120)
        c = mix("#a8785c", "#886058", r.uniform(0, 1))
        works(s, x, 194, w, r.uniform(18, 40), c)
        if r.random() < 0.55:
            for k in range(int(r.integers(1, 4))):
                cx, h = x + 10 + k * 13, r.uniform(56, 84)
                s.column(cx, 194 - h, 6, h, mix(c, "#000000", 0.08), 1); s.rect(cx, 197 - h, 6, 4, "#c06048", 1); s.rect(cx, 206 - h, 6, 4, "#c06048", 1)
                for q in range(9):                     # smoke
                    s.ellipse(cx + 4 + q * 5, 192 - h - q * 3, 4 + q * 1.3, 3 + q * 0.8, mix("#b89080", "#f0c890", q / 10), 1, texture="grain", amount=0.12)
        x += w + r.uniform(2, 26)
    x = 0
    while x < s.w:                                     # tanks, cranes and lines close by
        c = mix("#6c4c50", "#7c5850", r.uniform(0, 1))
        k = pick(s, 0, 1, 2)
        if k == 0:
            s.column(x, 178, 40, 30, c, 1); s.ellipse(x + 20, 178, 20, 3, mix(c, "#ffffff", 0.15), 1); x += 48
        elif k == 1:
            works(s, x, 208, 84, 24, c); x += 90
        else:
            crane(s, x + 20, 208, 80, c); x += 60
    haze(s, 214, 262, "#d8a070", 0.35)
    flyers(s, 26, 60, 110, ("#fff0d0", "#ff9060", "#ffe0a0"))
    return finish_far(s, 0.5)


def main():
    s = Scene(WIDTH, 288, 63)
    # 0-560 the yard gate
    bricks(s, 0, 120, 330, 90, "#b07858", 0, (16, 7)); cornice(s, 0, 114, 330, "#c89878", 12)
    graffiti(s, 30, 132, 180, 66, "AL QUOZ", ("#ff5080", "#ffe060", "#40d0e0"), 34)
    s.text(250, 134, "القوز", 24, "#40e0e0", anchor="mt"); s.text(249, 133, "القوز", 24, "#f8f8e8", anchor="mt")
    s.rect(330, 84, 12, 130, "#707478", 14, texture="streaks", amount=0.2); s.rect(520, 84, 12, 130, "#707478", 14, texture="streaks", amount=0.2)
    truss(s, 326, 72, 212, 14, "#d0a030", 18)
    sign(s, 430, 76, "المنطقة الصناعية ٣", 12, light="#ffd060", back="#281c1c", anchor="m", depth=22)
    for i in range(12):
        s.rect(344 + i * 15, 150, 2, 62, "#8c8c88", 6)
    s.rect(342, 150, 178, 2, "#a8a8a0", 7); s.rect(342, 180, 178, 2, "#a8a8a0", 7)
    drum(s, 300, WALL + 12); drum(s, 282, WALL + 12, "#c09030"); barrier(s, 440, WALL + 14)
    # 560-1200 the first hall: robots are repaired here
    x = art.stand(s, "warehouse", 560, WALL)
    x = art.stand(s, "repair", x + 2, WALL)
    x = art.stand(s, "warehouse", x + 2, WALL, mirror=True)
    art.stand(s, "repair", x + 2, WALL, mirror=True)
    sign(s, 800, 92, "تصليح روبوتات", 11, light="#60f0ff", second="ROBOT REPAIR", second_light="#ffb040", anchor="m", depth=18)
    slab(s, 590, 128, 150, "#8c8478", glow="#ffb040"); slab(s, 1000, 128, 160, "#8c8478", glow="#60f0ff")
    generator(s, 910, WALL + 12); crate(s, 742, WALL + 12, 22)
    # 1200-1800 the scrap yard
    x = art.stand(s, "junk", 1212, WALL, 0.56)
    x = art.stand(s, "boxes", x + 4, WALL, 0.56)
    x = art.stand(s, "junk", x + 6, WALL, 0.56, mirror=True)
    x = art.stand(s, "tea", x + 4, WALL, 0.56)
    art.stand(s, "boxes", x - 4, WALL, 0.56, mirror=True)
    slab(s, 1560, 112, 150, "#908878", rail="#c8b060")
    # 1800-2440 the gallery street: painted from end to end
    x = art.stand(s, "gallery", 1806, WALL)
    x = art.stand(s, "foundry", x + 2, WALL)
    x = art.stand(s, "gallery", x + 2, WALL, mirror=True)
    x = art.stand(s, "tea", x, WALL)
    sign(s, 1868, 76, "معرض", 11, light="#ff80c0", second="GALLERY 21", second_light="#ffffff", anchor="m", depth=18)
    awning(s, 1830, 176, 120, ("#c05838", "#f0dcc0"), 10); awning(s, 2280, 176, 120, ("#3c8c88", "#f0dcc0"), 10); slab(s, 2050, 176, 130, "#98887c", glow="#ff70b0")
    cable(s, 1800, 90, 2120, 88, 14, bulbs=("#ffd060", "#ff8060")); cable(s, 2120, 88, 2440, 90, 14, bulbs=("#ffd060", "#ff8060"))
    # 2480-3180 the store of weapons
    x = art.stand(s, "hangar", x + 14, WALL, 0.56)
    x = art.stand(s, "foundry", x + 2, WALL, 0.56, mirror=True)
    x = art.stand(s, "hangar", x + 2, WALL, 0.56, mirror=True)
    art.stand(s, "boxes", x + 2, WALL, 0.56)
    slab(s, 2510, 120, 180, "#8c8c80", glow="#ff6030"); slab(s, 2720, 160, 150, "#8c8c80", glow="#ff6030"); slab(s, 2950, 120, 190, "#8c8c80", glow="#ff6030")
    sandbags(s, 2650, WALL + 14, 5, 3); sandbags(s, 2880, WALL + 14, 4, 3); drum(s, 3150, WALL + 12); holes(s, 2490, 100, 3170, 200, 34)
    # 3180-3840 the open yard of the last fight
    art.stand(s, "boxes", 3196, WALL, 0.56); slab(s, 3200, 176, 120, "#8c8478", glow="#ff9040")
    for i in range(28):
        s.rect(3330 + i * 18, 156, 2, 58, "#90908c", 4)
    s.rect(3326, 156, 520, 2, "#b0b0a8", 6); s.rect(3326, 184, 520, 2, "#b0b0a8", 6)
    for x in (3400, 3640):
        s.column(x - 3, 78, 6, WALL - 70, "#706c68", 14, metal=0.3); s.rect(x - 20, 72, 40, 10, "#8c8880", 18)
        for k in range(3):
            s.rect(x - 16 + k * 12, 80, 8, 5, "#fff0c0", 18, light="#ffe8b0", glow=1.2)
        s.add_light(x, 228, 120, 34, "#ffd890", 0.4)
    art.stand(s, "junk", 3700, WALL, 0.56)
    ground(s, 0, WIDTH, "#a08c78", kerb="#706050", low="#504440", tile=84, texture="dirt", rough=0.3, glow="#ff9040")
    cracks(s, 0, WIDTH, 60); rubble(s, 1720, WALL + 14, 80, 34); rubble(s, 3330, WALL + 14, 60, 20); rubble(s, 540, WALL + 12, 50, 16)
    for x, a in ((700, 0.4), (1400, 0.5), (2100, 0.3), (2800, 0.5), (3500, 0.45)):
        soot(s, x, 238, 100, 24, a)
    for i in range(26):
        x = between(s, 0, WIDTH)
        s.ellipse(x, between(s, 222, 256), between(s, 12, 34), between(s, 1.2, 3), mix("#483c40", "#8070a0", s.rng.random() * 0.5))      # oil
    return s


PLATFORMS = [(590, 740, 128), (1000, 1160, 128), (1560, 1710, 112), (1830, 1950, 176), (2280, 2400, 176), (2050, 2180, 176), (2510, 2690, 120), (2720, 2870, 160), (2950, 3140, 120), (3200, 3320, 176)]
