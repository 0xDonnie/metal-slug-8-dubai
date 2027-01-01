"""Mission 2: Dubai Marina. A golden afternoon among yachts; something swims below the quay."""
import art
from kit2 import *
from paint import Scene
from sky import *

NAME, WIDTH = "marina", 3840
KEY = dict(key="#fff0cc", ambient="#7898b0", shadow=0.55, bloom=0.45, edge=0.32)


def far():
    if art.pictures(NAME):
        return art.far(NAME, 300, scale=0.5)
    s = Scene(2240, 288, 31, opaque=True)
    sky(s, [(0, "#2878b8"), (0.4, "#68b4d4"), (0.75, "#f0dcb0"), (1, "#ffd898")], 226, clouds=("#fff4dc", "#c8b8b0"), cloud=0.42, seed=8, sun=(520, 92, 20, "#fff0b0", 0.7))
    r, x = s.rng, -10
    while x < s.w:
        w = r.uniform(16, 32)
        tower(s, x, 230, w, r.uniform(50, 120), mix("#9cc0cc", "#e0ccb0", r.uniform(0, 0.8)), "#f0e0c0", share=0.1, kind=pick(s, "flat", "crown", "slant", "round", "steps"), step=(4, 5))
        x += w + r.uniform(0, 12)
    haze(s, 130, 232, "#f8e0b8", 0.55)
    x = -20
    while x < s.w:
        w = r.uniform(24, 44)
        if not 700 < x + w / 2 < 790:
            tower(s, x, 238, w, r.uniform(80, 176), mix("#5c94a8", "#c8a888", r.uniform(0, 1)), "#e8d8b8", lit="#fff0c0", share=0.3, kind=pick(s, "flat", "crown", "round", "steps", "slant", "flat"), shine=0.4, step=(4, 6))
        x += w + r.uniform(4, 34)
    tower(s, 716, 240, 56, 212, "#6ca4bc", "#e8d8b8", lit="#fff0c0", share=0.36, kind="twist", step=(4, 6))         # the turned tower
    tower(s, 1500, 240, 50, 190, "#7cb0b8", "#e8d8b8", lit="#fff0c0", share=0.36, kind="twist", step=(4, 6))
    haze(s, 190, 242, "#f0d8a8", 0.35)
    flyers(s, 40, 60, 110, ("#ffffff", "#ffe080", "#60e0ff"))
    for i in range(26):                                        # sails and boats on the water
        x, k, y = r.uniform(0, s.w), r.uniform(0.7, 1.5), T(241)
        s.poly([(x - 9 * k, y), (x + 10 * k, y), (x + 7 * k, y + 4), (x - 6 * k, y + 4)], "#f8f4ec", 3)
        if i % 2:
            s.poly([(x, y - 2), (x, y - 24 * k), (x + 9 * k, y - 2)], "#fffcf0", 3); s.poly([(x - 1, y - 2), (x - 1, y - 18 * k), (x - 7 * k, y - 2)], "#e8e0d0", 3)
        else:
            s.rect(x - 5 * k, y - 6 * k, 9 * k, 6 * k, "#e4e8e8", 3); s.rect(x - 4 * k, y - 5 * k, 7 * k, 2, "#305060", 3)
    water(s, 243, "#2888a0", "#fff4c8", reflect=0.5)
    return finish_far(s, 0.5)


def cafe(s, x, w, words, sub, light, cloth):
    panels(s, x, 92, w, WALL - 92, "#e4d8c4", 2, cell=(46, 26), amount=0.1)
    curtain(s, x + 8, WALL - 66, w - 16, 64, glass="#285870", sky="#f0e0c0", cell=(30, 64), lit=0.55, warm="#ffd8a0", depth=-6)
    curtain(s, x + 8, 100, w - 16, 26, glass="#306880", sky="#d8f0f0", cell=(22, 26), lit=0.3, depth=-3)
    awning(s, x + 10, 160, w - 20, cloth, 13)
    sign(s, x + w / 2, 122, words, 13, light=light, back="#20303c", second=sub, second_light="#ffffff", anchor="m", depth=14)


def main():
    s = Scene(WIDTH, 288, 33)
    # 0-560 the promenade: open water behind a rail
    railing(s, 0, 640, glow="#60e8ff", glass="#a8dce4")
    lamp(s, 60, 104, "#d8d4cc", "#fff0b0", both=True); lamp(s, 420, 104, "#d8d4cc", "#fff0b0", both=True)
    palms(s, [(150, 118, 12), (330, 104, -10), (560, 124, 14)])
    for x in (128, 308, 538):
        planter(s, x, 48, colour="#e0d8c8", glow="#60e8ff", flowers=("#ff70a0", "#ffd060"))
    sign(s, 236, 84, "مرسى دبي", 14, light="#ffffff", back="#1c6484", second="DUBAI MARINA", second_light="#a0f0ff", anchor="m", depth=18, frame="#60e8ff")
    post(s, 200, 120, WALL + 6, 5, "#d8d4cc"); post(s, 272, 120, WALL + 6, 5, "#d8d4cc")
    parasol(s, 470, WALL + 10); hovercar(s, 24, WALL + 14, "#38a0b0", glow="#60ffe0")
    # 640-1290 the club, a restaurant and flats
    x = art.stand(s, "fish", 640, WALL)
    x = art.stand(s, "flats", x - 16, WALL)
    x = art.stand(s, "club", x + 4, WALL)
    x = art.stand(s, "fish", x - 14, WALL, mirror=True)
    art.stand(s, "taxi", x - 8, WALL)
    slab(s, 650, 160, 190, "#e0d4c0", glow="#60e8ff"); slab(s, 864, 160, 190, "#e0d4c0", glow="#60e8ff"); slab(s, 1078, 160, 202, "#e0d4c0", glow="#60e8ff")
    slab(s, 700, 88, 220, "#e0d4c0", glow="#60e8ff", rail="#f0ece4")
    slab(s, 1010, 88, 200, "#e0d4c0", glow="#60e8ff", rail="#f0ece4")
    sign(s, 706, 104, "سمك", 12, light="#60f0ff", second="FISH + ROBOT CHEF", second_light="#ffffff", depth=16)
    # 1330-2010 the first big yacht
    railing(s, 1290, 1360); railing(s, 1890, 2060)
    art.stand(s, "liner", 1366, WALL + 4)
    sandbags(s, 1330, WALL + 12, 4, 3)
    crate(s, 1760, WALL + 12, 24, "#8c7c50"); crate(s, 1786, WALL + 12, 20)
    palms(s, [(1985, 120, -14)]); planter(s, 1962, 46, colour="#e0d8c8", glow="#60e8ff")
    # 2060-2660 the boat yard and the command post
    x = art.stand(s, "boats", 2070, WALL)
    x = art.stand(s, "boats", x + 4, WALL, mirror=True)
    x = art.stand(s, "command", x + 6, WALL)
    art.stand(s, "taxi", x - 10, WALL)
    sign(s, 2214, 73, "ورشة القوارب", 12, light="#ffd060", second="BOAT YARD 7", second_light="#80f0ff", anchor="m", depth=18)
    slab(s, 2100, 116, 200, "#a0a8a4", glow="#ffc040"); slab(s, 2390, 152, 200, "#a0a8a4", glow="#ffc040")
    generator(s, 2330, WALL + 12); drum(s, 2340, WALL + 12, "#3080a0"); drum(s, 2590, WALL + 12, "#d0a030")
    # 2700-3370 containers, then two smaller yachts at their moorings
    railing(s, 2680, 2790)
    container(s, 2700, WALL + 8, 120, 46, "#c85838", "DP-88"); container(s, 2712, WALL - 38, 110, 44, "#2c88a0", "MARINA")
    railing(s, 2790, 3376, glow="#60e8ff")
    art.stand(s, "yacht", 2838, WALL + 4, scale=0.62)
    art.stand(s, "yacht", 3130, WALL + 4, mirror=True, grade=(0.92, 0.98, 1.0))
    drone_pad(s, 2860, WALL + 14); barrier(s, 3230, WALL + 14)
    # 3380-3840 the end of the pier: all water behind
    railing(s, 3376, 3656, glow="#60e8ff")
    palms(s, [(3440, 112, 10)])
    planter(s, 3416, 48, colour="#e0d8c8", glow="#60e8ff")
    lamp(s, 3620, 104, "#d8d4cc", "#fff0b0", both=True)
    boardwalk(s, 0, WIDTH)
    # a narrow pier where the submarine comes up: open water in front of it
    s.rect(3384, 237, 456, 3, "#c8a880", 36, texture="streaks", amount=0.15); s.rect(3384, 240, 456, 6, "#6c5238", 33, texture="streaks", amount=0.3)
    s.rect(3384, 241, 456, 1.5, "#50e0ff", light="#50e0ff", glow=0.8)
    for i in range(8):
        s.column(3396 + i * 58, 242, 9, 22, "#54402c", 28)
    sea(s, 3384, WIDTH, 250, "#1c9cc0", bright="#d8ffff", depth=24)
    # its end is torn off: the kraken comes up out of the water there
    sea(s, 3664, WIDTH, WALL - 6, "#1c9cc0", bright="#d8ffff", depth=30)
    for row, y in enumerate(range(WALL, 250, 5)):               # broken ends of the planks
        end = 3664 + [10, 26, 4, 18, 32, 8, 22, 2][row % 8]
        s.rect(3656, y, end - 3656, 5, mix("#b08a62", pick(s, "#000000", "#ffe0b0"), between(s, 0.05, 0.2)), 34, texture="streaks", amount=0.3)
        s.rect(3656, y, end - 3656, 1, "#6c5238", 34); s.poly([(end, y), (end + between(s, 3, 9), y + 2.5), (end, y + 5)], "#d8b080", 34)
    for x in (3700, 3752, 3804):                                # one beam is left, on its piles
        s.column(x, FEET + 2, 8, 24, "#54402c", 36)
    s.rect(3656, FEET - 3, WIDTH - 3656, 3, "#c8a070", 40, texture="streaks", amount=0.3); s.rect(3656, FEET, WIDTH - 3656, 5, "#6c5238", 38, texture="streaks", amount=0.3)
    soot(s, 2470, 236, 80, 24, 0.5); rubble(s, 2650, WALL + 14, 60, 18, ("#b8a080", "#807060"))
    return s


PLATFORMS = [(650, 840, 160), (864, 1054, 160), (1078, 1280, 160), (700, 920, 88), (1010, 1210, 88), (1396, 1896, 152), (1476, 1756, 120),
             (2100, 2300, 120), (2390, 2590, 152), (2700, 2820, 128), (2880, 3080, 144), (3160, 3330, 160)]
