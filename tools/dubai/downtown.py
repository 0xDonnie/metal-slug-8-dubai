"""Mission 1: Downtown. Dusk below the tallest tower of the world, which has grown again."""
import art
from kit import *
from paint import Scene
from sky import *

NAME, WIDTH = "downtown", 3840
SECOND = True
KEY = dict(key="#ffe2cc", ambient="#6a68a8", shadow=0.6, bloom=0.62, edge=0.3)


def far():
    if art.pictures(NAME):
        return art.far(NAME, 340)
    s = Scene(2240, 288, 11, opaque=True)
    sky(s, [(0, "#1c1c50"), (0.3, "#48307c"), (0.55, "#a84880"), (0.78, "#f08060"), (1, "#ffd090")], 226,
        clouds=("#ffa888", "#6a3a78"), cloud=0.47, stars=160, seed=5, sun=(1500, 206, 26, "#ffb070", 0.55))
    r = s.rng
    x = -10
    while x < s.w:                                     # three rows, the nearer the darker
        w = r.uniform(14, 30)
        tower(s, x, 230, w, r.uniform(36, 92), mix("#b8648a", "#f09a78", r.uniform(0, 0.4)), "#f0a080", share=0.12, kind=pick(s, "flat", "crown", "slant", "round", "steps"), step=(4, 5))
        x += w + r.uniform(-4, 10)
    haze(s, 150, 230, "#f89a78", 0.5)
    x = -20
    while x < s.w:
        w = r.uniform(20, 38)
        if not 800 < x + w / 2 < 1000:
            tower(s, x, 236, w, r.uniform(60, 138), mix("#5c3a78", "#88487e", r.uniform(0, 1)), "#b86080", share=0.33, kind=pick(s, "flat", "crown", "slant", "round", "steps", "twist"), step=(4, 6))
        x += w + r.uniform(-2, 18)
    spire(s, 900, 238, 206, "#8c7cb8", "#c87c94")
    haze(s, 190, 240, "#c86a80", 0.42)
    flyers(s, 60, 92, 150)
    x = 0
    while x < s.w:
        w = r.uniform(26, 52)
        if not 830 < x + w / 2 < 970:
            tower(s, x, 252, w, r.uniform(26, 78), mix("#2e2454", "#432c60", r.uniform(0, 1)), "#6a3c70", share=0.42, kind=pick(s, "flat", "flat", "slant", "steps", "round"), step=(5, 6), lit=pick(s, "#ffd890", "#90e8ff", "#ffb0d0"))
        x += w + r.uniform(4, 30)
    water(s, 240, "#38285c", "#ffc0a0", reflect=0.62)
    return finish_far(s)


def shop(s, x, w, words, sub, light, inside="#ffd0a0", top=96):
    """A shop of the mall: glass with goods behind it, a lit sign, a floor of offices above."""
    panels(s, x, top, w, WALL - top, "#786c80", 2, cell=(48, 30))
    curtain(s, x + 10, WALL - 62, w - 20, 60, glass="#2c3c5c", sky="#e08c98", cell=(28, 60), lit=0.9, warm=inside, depth=-6)
    for i in range(int((w - 40) / 30)):
        px = x + 22 + i * 30
        s.rect(px, WALL - 14, 16, 14, "#3a3040", -2)
        kind = i % 3
        if kind == 0:
            s.column(px + 5, WALL - 34, 6, 20, light, 0); s.ball(px + 8, WALL - 37, 3.5, "#e8c8b0", 0)
        elif kind == 1:
            s.rect(px + 2, WALL - 26, 12, 12, mix(light, "#ffffff", 0.3), 0, light=light, glow=0.3)
        else:
            s.ball(px + 8, WALL - 21, 6, "#e0c060", 0, metal=0.8)
    s.rect(x + 4, WALL - 72, w - 8, 10, "#4c4458", 12, texture="streaks", amount=0.15)
    s.rect(x + 4, WALL - 63, w - 8, 1.6, light, light=light, glow=1.1)
    sign(s, x + w / 2, WALL - 100, words, 15, light=light, second=sub, second_light="#ffffff", anchor="m", depth=14)


def main():
    s = Scene(WIDTH, 288, 21)
    r = s.rng
    # 0-520 the metro station and the square before it
    viaduct(s, -40, 700, 66, 236, "#b0a4b4", "#40d0ff", train=(180, 250))
    x = art.stand(s, "metro", 40, WALL, 0.6)
    sign(s, 138, 122, "محطة وسط المدينة", 10, light="#ffffff", back="#b02848", second="DOWNTOWN", second_light="#ffe0e0", anchor="m", depth=22)
    art.stand(s, "robots", x + 34, WALL)
    palm(s, 452, WALL + 8, 104, -10, 38, green="#4f7c4a", dark="#24304c", lights="#ffc060")
    planter(s, 430, 48, glow="#ff70b0", colour="#8c8494")
    lamp(s, 540, 116, "#6a6480", "#80e8ff", both=True)
    # 590-1240 the mall
    x = art.stand(s, "mall", 600, WALL)
    x = art.stand(s, "cafe", x, WALL)
    x = art.stand(s, "lobby", x - 4, WALL)
    x = art.stand(s, "cafe", x - 2, WALL, mirror=True)
    art.stand(s, "mall", x, WALL, mirror=True)
    awning(s, 624, 160, 150, ("#c03858", "#f0d8c8"), 13)
    slab(s, 830, 160, 170, "#9890a4", glow="#ff60c0")
    awning(s, 1056, 160, 160, ("#2c78a0", "#e0e8f0"), 13)
    slab(s, 860, 108, 140, "#8c849c", glow="#50e8ff", rail="#c0b8cc")
    # 1260-1980 the lake with its fountain: here the tower stands free
    for x in range(1262, 1980, 24):
        s.rect(x, WALL - 24, 3, 26, "#c0b4c4", 12)
    s.rect(1250, WALL - 27, 740, 4, "#e0d4dc", 15)
    s.rect(1250, WALL - 12, 740, 2, "#a89cac", 13)
    s.rect(1250, WALL - 3, 740, 5, "#887c90", 10, texture="stone", amount=0.15)
    lamp(s, 1290, 108, "#6a6480", "#80e8ff")
    for x, h, lean in ((1350, 120, 10), (1880, 128, -12)):
        palm(s, x, WALL + 8, h, lean, 40, green="#50804c", dark="#222c4c", lights="#ffc060")
        planter(s, x - 22, 46, glow="#40e0ff", colour="#8c8494")
    slab(s, 1430, 160, 150, "#a098ac", glow="#40e0ff")          # floating terraces
    slab(s, 1610, 128, 130, "#a098ac", glow="#ff70b0")
    for x, y in ((1450, 168), (1560, 168), (1630, 136), (1720, 136)):
        s.ellipse(x, y + 3, 9, 4, "#404858", 22)
        s.ellipse(x, y + 6, 6, 2, "#60e8ff", 22, light="#60e8ff", glow=1.2, blink=0)
    hovercar(s, 1770, WALL + 12, "#c8a038")
    sandbags(s, 1640, WALL + 12, 5, 3)
    crate(s, 1470, WALL + 10, 24)
    crate(s, 1494, WALL + 10, 20, "#5c6a58")
    # 1980-2580 a tower being built by machines, taken by soldiers
    x = art.stand(s, "site", 1990, WALL)
    x = art.stand(s, "site", x + 6, WALL, mirror=True)
    x = art.stand(s, "site", x + 6, WALL)
    art.stand(s, "post", x - 6, WALL)
    scaffold(s, 2030, 0, 480, 2)
    truss(s, 1960, 24, 560, 12, "#d8a030", 26)
    sign(s, 2210, 70, "ممنوع الدخول", 11, light="#ff5040", back="#201418", second="KEEP OUT", second_light="#ffc040", depth=18)
    generator(s, 2120, WALL + 10)
    for x in (2250, 2268, 2284):
        drum(s, x, WALL + 10, pick(s, "#a03828", "#3c6a8c", "#a03828"))
    crate(s, 2390, WALL + 10, 28); crate(s, 2420, WALL + 10, 22, "#7a6a40")
    # 2600-3140 the old souk, with its wooden screens
    x = art.stand(s, "souk", 2616, WALL)
    x = art.stand(s, "cafe", x, WALL)
    x = art.stand(s, "souk", x, WALL, mirror=True)
    x = art.stand(s, "souk", x, WALL)
    art.stand(s, "cafe", x, WALL, mirror=True)
    slab(s, 2640, 134, 200, "#a87048", 7, glow=None, rail="#7a4e2c")
    slab(s, 2910, 134, 180, "#a87048", 7, glow=None, rail="#7a4e2c")
    awning(s, 2740, 172, 110, ("#287890", "#e8d0a0"), 10, 20, 11)
    cable(s, 2600, 70, 2870, 72, 12, bulbs=("#ffd060", "#ff80a0", "#70e0ff"))
    cable(s, 2870, 72, 3140, 70, 12, bulbs=("#ffd060", "#ff80a0", "#70e0ff"))
    sign(s, 2820, 92, "السوق", 13, light="#ffe0a0", back="#3a2018", second="SOUK 2126", second_light="#50e8ff", depth=18)
    # 3160-3840 the foot of the tower: open ground for the last fight
    art.stand(s, "tower", 3158, WALL, 0.633)
    ground(s, 0, WIDTH, "#a4949c", glow="#40c8ff")
    cracks(s, 1980, 2580, 14); cracks(s, 3300, 3840, 10)
    rubble(s, 2560, WALL + 14, 90, 40); rubble(s, 1230, WALL + 12, 50, 16)
    soot(s, 2470, 190, 70, 40); soot(s, 3500, 238, 90, 26, 0.45)
    for x in (70, 160, 292, 380, 700, 912, 1130):
        s.add_light(x, 226, 60, 20, "#ff90b0" if x > 600 else "#60d8ff", 0.35)
    return s


# One-way platforms: (first pixel, last pixel, height of the surface); all heights are multiples of 8.
PLATFORMS = [(624, 774, 160), (830, 1000, 160), (1056, 1216, 160), (860, 1000, 112), (1430, 1580, 160), (1610, 1740, 128),
             (2030, 2510, 168), (2030, 2510, 120), (2640, 2840, 136), (2910, 3090, 136), (2740, 2850, 176)]
