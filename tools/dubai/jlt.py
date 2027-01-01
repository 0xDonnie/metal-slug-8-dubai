"""Mission 3: Jumeirah Lakes Towers. Night, green water, and towers in groups with letters."""
import art
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "jlt", 3840
KEY = dict(key="#b8d8e8", ambient="#40507c", shadow=0.6, bloom=0.85, edge=0.36)


def far():
    if art.pictures(NAME):
        return art.far(NAME, 300, scale=0.5)
    s = Scene(2240, 288, 41, opaque=True)
    sky(s, [(0, "#060a20"), (0.4, "#0c2040"), (0.8, "#14485c"), (1, "#2c8c84")], 226, clouds=("#1c5060", "#0a1c34"), cloud=0.45, stars=420, seed=14, sun=(1240, 60, 15, "#d8f0ff", 0.35))
    r, x = s.rng, -10
    while x < s.w:
        w = r.uniform(14, 28)
        tower(s, x, 232, w, r.uniform(40, 110), mix("#14384c", "#1c4c5c", r.uniform(0, 1)), "#2c8080", lit="#80e8d8", share=0.3, kind=pick(s, "flat", "crown", "slant", "round", "steps"), step=(3, 5))
        x += w + r.uniform(-2, 8)
    haze(s, 160, 232, "#2c8c84", 0.4)
    x = -30
    while x < s.w:                                     # groups of three, as they stand round their lakes
        for k in range(3):
            w = r.uniform(26, 38)
            h = r.uniform(110, 190)
            c = mix("#0c1c34", "#142c44", r.uniform(0, 1))
            tower(s, x, 240, w, h, c, "#1c5060", lit=pick(s, "#ffe0a0", "#a0f0ff", "#c0ffd0"), share=0.46, kind=pick(s, "flat", "flat", "steps", "round", "slant"), shine=0.12, step=(4, 6))
            g = pick(s, "#40ffd0", "#40c8ff", "#a060ff", "#ff50a0")
            hh = h * 0.62
            if k % 3 == 0:                             # one with a line of light, one with a lit crown, one dark
                s.rect(x + w * 0.4, T(240) - hh + 6, 1.3, hh * 0.7, g, light=g, glow=0.9)
            elif k == 1:
                for q in range(3):
                    s.rect(x + 1, T(240) - hh + 4 + q * 4, w * 0.85 - 2, 1, g, light=g, glow=0.8 - 0.2 * q)
            x += w + r.uniform(2, 8)
        x += r.uniform(30, 90)
    flyers(s, 90, 50, 120, ("#60ffe0", "#ff60a0", "#ffe080"))
    haze(s, 214, 244, "#1c6868", 0.35)
    water(s, 241, "#083440", "#60ffe0", reflect=0.8)
    return finish_far(s, 1.0)


def lobby(s, x, w, letter, light, words):
    """The foot of a tower: glass hall below, flats above, a big lit letter."""
    curtain(s, x, 0, w, 104, glass="#142c48", sky="#2c7884", frame="#50687c", cell=(28, 26), lit=0.4, warm="#ffe0a0", depth=-2)
    panels(s, x, 100, w, 22, "#486070", 8, cell=(50, 22))
    curtain(s, x + 8, 122, w - 16, WALL - 122, glass="#1c3c58", sky="#48a8a8", frame="#6c8494", cell=(36, 44), lit=0.6, warm=mix(light, "#ffffff", 0.4), depth=-8)
    s.rect(x, 119, w, 2.5, light, light=light, glow=1.2)
    for a in (x, x + w - 14):
        s.column(a, 0, 14, WALL + 4, "#58708c", 10, bulge=8, metal=0.4)
        s.rect(a + 6, 10, 2, 180, light, light=light, glow=0.7)
    s.rect(x + w / 2 - 23, 68, 46, 46, "#0c1420", 14, radius=4); neon(s, x + w / 2 - 21, 70, 42, 42, light, glow=1.2)
    s.text(x + w / 2, 74, letter, 33, light, anchor="mt", light=light, glow=1.2)
    door(s, x + w / 2 - 26, 164, 52, 46, "#2c4458", glow=light)
    sign(s, x + w / 2, 128, words, 11, light="#ffffff", back="#102030", anchor="m", depth=10)


def main():
    s = Scene(WIDTH, 288, 43)
    # 0-520 the station above the road
    viaduct(s, -60, 760, 62, 250, "#5c7084", "#40ffd8", train=(250, 300))
    railing(s, 0, 560, colour="#80a0a8", glow="#40ffd8", glass="#2c6070")
    sign(s, 150, 104, "أبراج بحيرات الجميرا", 11, light="#ffffff", back="#104048", second="JLT", second_light="#40ffd8", anchor="m", depth=18, frame="#40ffd8")
    post(s, 100, 140, WALL + 6, 5, "#80a0a8"); post(s, 200, 140, WALL + 6, 5, "#80a0a8")
    palms(s, [(320, 98, 12), (520, 110, -10)], green="#3c8468", dark="#143c40", lights="#40ffd8")
    for x in (298, 498):
        planter(s, x, 46, colour="#506878", glow="#40ffd8", green="#2c7858")
    hovercar(s, 380, WALL + 14, "#6040a0", glow="#ff60d0")
    # 600-960 tower D
    x = art.stand(s, "office", 600, WALL)
    x = art.stand(s, "tram", x - 4, WALL)
    art.stand(s, "arcade", x, WALL)
    sign(s, 671, 86, "برج دال", 12, light="#40ffd8", anchor="m", depth=18)
    awning(s, 640, 176, 110, ("#207878", "#c0f0e8"), 10); slab(s, 820, 160, 120, "#587080", glow="#40ffd8")
    # 960-1500 the first lake with a bridge of light
    railing(s, 960, 1500, colour="#80a0a8", glow="#40ffd8", glass="#2c6070")
    slab(s, 1010, 160, 190, "#6c8898", glow="#40ffd8"); slab(s, 1240, 128, 190, "#6c8898", glow="#a060ff", rail="#90b0b8")
    for x in (1026, 1180, 1260, 1410):
        y = 168 if x < 1210 else 136
        s.ellipse(x, y + 5, 7, 2.5, "#60ffe0", 22, light="#60ffe0", glow=1.3, blink=0)
    palms(s, [(985, 116, 10), (1474, 108, -12)], green="#3c8468", dark="#143c40", lights="#a060ff")
    lamp(s, 1220, 110, "#587080", "#60ffe0", both=True)
    bush(s, 1330, WALL + 10, 90, 18, green="#2c7858", dark="#103c3c", flowers=("#60ffe0", "#ff80d0"))
    # 1500-2100 the street of kitchens
    x = art.stand(s, "shawarma", 1496, WALL, 0.55)
    x = art.stand(s, "screens", x - 12, WALL, 0.55)
    x = art.stand(s, "garage", x - 6, WALL, 0.55)
    x = art.stand(s, "shawarma", x, WALL, 0.55, mirror=True)
    art.stand(s, "arcade", x, WALL, 0.55)
    awning(s, 1510, 144, 176, ("#a02850", "#f0d0c0"), 12); slab(s, 1706, 144, 176, "#587080", glow="#40ffd8"); awning(s, 1902, 144, 176, ("#5038a0", "#c0b0f0"), 12)
    sign(s, 1560, 96, "نودلز", 13, light="#ff5080", second="NOODLES", second_light="#ffffff", anchor="m", depth=16)
    crate(s, 1700, WALL + 12, 22); drum(s, 1900, WALL + 12, "#a04870"); sandbags(s, 2040, WALL + 12, 4, 3)
    # 2100-2480 tower M, held by soldiers
    x = art.stand(s, "radar", 2110, WALL, 0.55)
    x = art.stand(s, "glass", x - 2, WALL, 0.55)
    art.stand(s, "radar", x - 4, WALL, 0.55, mirror=True)
    slab(s, 2170, 160, 240, "#587080", glow="#ff5090"); holes(s, 2120, 100, 2460, 200, 26); generator(s, 2300, WALL + 12)
    # 2480-3080 the second lake, a broken footbridge
    railing(s, 2480, 3080, colour="#80a0a8", glow="#40ffd8", glass="#2c6070")
    slab(s, 2520, 128, 160, "#6c8898", glow="#40ffd8", rail="#90b0b8"); slab(s, 2760, 128, 150, "#6c8898", glow="#40ffd8"); slab(s, 2640, 168, 150, "#6c8898", glow="#a060ff")
    for x in (2540, 2660, 2780, 2890):
        s.ellipse(x, 141, 7, 2.5, "#60ffe0", 22, light="#60ffe0", glow=1.3)
    rubble(s, 2720, WALL + 14, 70, 28, ("#587080", "#405060", "#80a0a8"))
    palms(s, [(2500, 118, 12), (3040, 112, -10)], green="#3c8468", dark="#143c40", lights="#40ffd8")
    lamp(s, 2840, 110, "#587080", "#ff80c0", both=True)
    # 3080-3840 the square on the big lake: room for a walking machine
    art.stand(s, "walkway", 3082, WALL, 0.56)
    railing(s, 3280, 3840, colour="#80a0a8", glow="#a070ff", glass="#2c6070")
    palms(s, [(3330, 110, 10)], green="#3c8468", dark="#143c40", lights="#a070ff"); planter(s, 3308, 46, colour="#506878", glow="#a070ff", green="#2c7858")
    lamp(s, 3430, 108, "#587080", "#c0a0ff", both=True); lamp(s, 3720, 108, "#587080", "#c0a0ff", both=True)
    barrier(s, 3140, WALL + 14); crate(s, 3220, WALL + 12, 26)
    ground(s, 0, WIDTH, "#64788a", kerb="#3c4c5c", low="#202c3c", glow="#40ffd8")
    for x in range(60, WIDTH, 150):
        s.add_light(x, 232, 70, 22, pick(s, "#40ffd8", "#ff60a0", "#a070ff", "#60c0ff"), 0.5)
    for i in range(60):                                  # it has rained
        x, y = between(s, 0, WIDTH), between(s, 218, 258)
        s.ellipse(x, y, between(s, 10, 30), between(s, 1, 2.4), "#7cb0bc", light=pick(s, "#208070", "#802850", "#404090"), glow=0.35)
    cracks(s, 2110, 2900, 12); soot(s, 2400, 236, 70, 22, 0.5)
    return s


PLATFORMS = [(640, 750, 176), (820, 940, 160), (1010, 1200, 160), (1240, 1430, 128), (1510, 1686, 144), (1706, 1882, 144), (1902, 2078, 144),
             (2170, 2410, 160), (2520, 2680, 128), (2760, 2910, 128), (2640, 2790, 168)]
