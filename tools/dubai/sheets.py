"""Which figure of which drawn sheet is which picture of the game, and how big. Numbers of the boxes: python tools/dubai/cast.py <sheet>."""
from pathlib import Path

import numpy as np

from cast import Kind, sheet

ART = Path(__file__).resolve().parent / "art"
KINDS = {}


def turned(kind, name, source, box, factor, angles):
    for angle in angles:
        kind.cut(f"{name}_{str(angle).replace('-', 'm').replace('.', '_')}", source, box, factor, "middle", angle)


def falcon():
    k, s = Kind(2), sheet("boss-falcon")
    for name, box, middle in (("up", (54, 0, 440, 322), (195, 215)), ("level", (449, 114, 1026, 297), (725, 215)),
                              ("down", (18, 406, 485, 671), (255, 480)), ("dive", (552, 330, 960, 652), (735, 520))):
        k.cut(name, s, box, 0.36, middle)                  # the middle: the bird's breast
    return k


def android():
    k, s = Kind(1), sheet("enemy-android")
    f = 0.225
    row = {1: 200, 2: 430, 3: 654}
    for name, box, x, y in (("run0", (54, 15, 221, 204), 140, 1), ("run1", (295, 15, 446, 204), 378, 1), ("run2", (512, 15, 709, 204), 605, 1),
                            ("run3", (761, 15, 943, 204), 855, 1), ("stand", (57, 225, 213, 434), 128, 2), ("aim", (274, 225, 464, 434), 366, 2),
                            ("fire", (478, 225, 706, 434), 622, 2), ("throwing", (756, 225, 950, 434), 862, 2), ("jump", (49, 452, 220, 622), 130, 3),
                            ("hit", (260, 452, 480, 658), 345, 3), ("knees", (492, 480, 708, 658), 610, 3), ("heap", (729, 540, 1000, 658), 860, 3)):
        k.cut(name, s, box, f, (x, 622 if name == "jump" else row[y]))
    return k


def kraken():
    k, s = Kind(3), sheet("boss-kraken")
    k.cut("shut", s, (8, 6, 419, 330), 0.42, (215, 316))
    k.cut("open", s, (14, 330, 419, 676), 0.42, (217, 644))
    k.pictures = [afloat(*p) for p in k.pictures]
    return k


def afloat(colour, solid, ax, ay):
    """In the water: nothing of it below the line of the water, and foam where it comes out."""
    side, line = 8, ay + 1
    h, w = solid.shape
    tall = max(h, line + 8)
    c, s = np.zeros((tall, w + 2 * side, 3), np.float32), np.zeros((tall, w + 2 * side), bool)
    c[:h, side:-side], s[:h, side:-side] = colour, solid
    there = np.flatnonzero(s[max(0, line - 14):line + 1].any(0))
    for x in range(w + 2 * side):
        y = line + int(round(1.6 * np.sin(x * 0.31) + 1.2 * np.sin(x * 0.83 + 1)))
        s[y:, x] = False
        if not len(there) or x < there[0] - side or x > there[-1] + side:
            continue
        for k, tint in enumerate(("#f4ffff", "#f4ffff", "#a8ecf4", "#58c4d8", "#2c9cc0")):
            if y + k < tall and (k < 3 or (x + k) % 2 == 0):
                c[y + k, x] = [int(tint[i:i + 2], 16) / 255 for i in (1, 3, 5)]
                s[y + k, x] = True
    return c, s, ax + side, ay


def tentacle():
    k, s = Kind(2), sheet("boss-kraken")
    for name, box, x in (("straight", (418, 60, 556, 645), 491), ("curl", (546, 135, 713, 645), 635), ("strike", (658, 294, 892, 645), 780), ("coil", (882, 359, 1024, 645), 961)):
        k.cut(name, s, box, 0.26, (x, 642))
    k.pictures = [through(*p) for p in k.pictures]
    return k


def through(colour, solid, ax, ay):
    """It has broken through the planks: a dark hole behind its foot, splinters around it."""
    wide, h, w = 22, *solid.shape
    left, right = max(0, wide + 2 - ax), max(0, ax + wide + 2 - w)
    tall = max(h, ay + 7)
    c, s = np.zeros((tall, w + left + right, 3), np.float32), np.zeros((tall, w + left + right), bool)
    c[:h, left:left + w], s[:h, left:left + w] = colour, solid
    ax += left
    y, x = np.mgrid[:tall, :c.shape[1]]
    hole = ((x - ax) / wide) ** 2 + ((y - ay) / 5.0) ** 2 < 1
    c[hole & ~s] = (0.10, 0.07, 0.06)
    s |= hole
    for k in range(11):                                         # splinters stand up at its near and far edge
        at, high = ax - wide + 1 + k * 4, 3 + (k * 7) % 5
        edge = ay + int(round(4.5 * (1 - ((at - ax) / wide) ** 2) ** 0.5))
        for i in range(high):
            for j in range(max(1, 3 - i * 3 // high)):
                if 0 <= at + j < c.shape[1] and 0 <= edge - i < tall:
                    c[edge - i, at + j] = (0.86, 0.68, 0.46) if j == 0 else (0.55, 0.40, 0.26)
                    s[edge - i, at + j] = True
    return c, s, ax, ay


def serpent():
    k, s = Kind(3), sheet("boss-serpent")
    turns = (-90, -67.5, -45, -22.5, 0, 22.5, 45, 67.5, 90)
    turned(k, "shut", s, (28, 70, 490, 327), 0.25, turns)
    turned(k, "open", s, (525, 70, 981, 362), 0.25, turns)
    turned(k, "car", s, (14, 448, 340, 596), 0.24, turns[1:])
    turned(k, "burning", s, (342, 418, 660, 602), 0.24, turns[1:])
    turned(k, "tail", s, (661, 448, 1014, 596), 0.24, turns)
    return k


def scorpion():
    k, s = Kind(3), sheet("boss-scorpion")
    k.cut("walk0", s, (24, 83, 485, 336), 0.38, (250, 330))
    k.cut("walk1", s, (526, 83, 1002, 339), 0.38, (750, 330))
    k.cut("claw_open", s, (8, 432, 282, 628), 0.32, (262, 530))
    k.cut("claw_shut", s, (295, 452, 564, 604), 0.32, (545, 530))
    turned(k, "link", s, (598, 486, 731, 594), 0.26, (0, 22.5, 45, 67.5, 90, 112.5, 135, 157.5))
    turned(k, "sting", s, (754, 408, 985, 629), 0.32, (-45, -22.5, 0, 22.5, 45))
    return k


def giant():
    k, s = Kind(3), sheet("boss-giant")
    for name, box, middle in (("walk", (72, 4, 444, 306), (258, 303)), ("stand", (544, 4, 939, 306), (741, 303)),
                              ("raise", (109, 309, 467, 670), (300, 666)), ("smash", (526, 340, 978, 670), (790, 666))):
        k.cut(name, s, box, 0.47, middle)
    return k


def genie():
    k, s = Kind(3), sheet("boss-genie")
    for name, box, middle in (("folded", (138, 4, 406, 328), (250, 165)), ("hands", (515, 4, 944, 332), (775, 165)),
                              ("core", (16, 332, 508, 674), (256, 500)), ("broken", (561, 332, 995, 674), (750, 500))):
        k.cut(name, s, box, 0.47, middle)
    return k


def guard():
    k, s = Kind(1), sheet("enemy-guard")
    f = 0.225
    for name, box, middle in (("blade_run0", (40, 30, 255, 215), (165, 206)), ("blade_run1", (285, 30, 480, 215), (385, 206)),
                              ("blade_up", (545, 8, 728, 215), (635, 206)), ("blade_cut", (745, 35, 1012, 210), (905, 202)),
                              ("shield_walk0", (32, 235, 225, 430), (135, 422)), ("shield_walk1", (290, 235, 472, 430), (390, 424)),
                              ("shield_shoot", (490, 240, 765, 430), (675, 424)), ("shield_down", (812, 270, 995, 428), (905, 422)),
                              ("rocket_aim", (20, 468, 222, 666), (125, 658)), ("rocket_fire", (258, 468, 505, 666), (365, 658)),
                              ("jet_fly", (542, 460, 715, 640), (610, 545)), ("jet_fire", (735, 460, 1000, 642), (885, 545))):
        k.cut(name, s, box, f, middle)
    # Nobody drew the one with the launcher walking: his upper half on the legs of the one with the sabre.
    colour, alpha = s
    for name, (x0, x1), hip in (("rocket_walk0", (108, 250), 172), ("rocket_walk1", (335, 460), 392)):
        c, a = np.zeros((200, 260, 3), np.float32), np.zeros((200, 260), np.float32)
        legs, at = np.s_[133:212, x0:x1], np.s_[112:191, 125 - hip + x0:125 - hip + x1]
        c[at], a[at] = colour[legs], alpha[legs]
        a[112:122, :80] = 0                                     # the tip of the sabre
        body = alpha[468:584, 20:240] > 0.02
        c[:116, 20:240][body], a[:116, 20:240][body] = colour[468:584, 20:240][body], alpha[468:584, 20:240][body]
        k.cut(name, (c, a), (0, 0, 260, 200), f, (125, 185))
    return k


def machines():
    k, s = Kind(2), sheet("enemy-machines")
    for name, box, middle in (("drone0", (20, 30, 330, 212), (170, 125)), ("drone1", (360, 30, 672, 212), (512, 125)), ("drone_broken", (708, 8, 1008, 222), (850, 130))):
        k.cut(name, s, box, 0.24, middle)
    for name, box, middle in (("dog0", (15, 255, 348, 426), (180, 416)), ("dog1", (375, 255, 652, 430), (520, 420)), ("dog_leap", (685, 240, 1015, 422), (850, 412))):
        k.cut(name, s, box, 0.2, middle)
    for name, box, middle in (("tank", (28, 455, 330, 660), (185, 652)), ("tank_fire", (308, 455, 672, 660), (528, 652)), ("tank_wreck", (704, 440, 1002, 662), (860, 654))):
        k.cut(name, s, box, 0.36, middle)
    return k


def things():
    k, s = Kind(3), sheet("enemy-things")
    for name, box, middle, f in (("feather", (38, 42, 252, 142), (120, 100), 0.17), ("bolt", (284, 62, 504, 126), (370, 97), 0.15), ("ball", (555, 38, 742, 148), (610, 97), 0.2),
                                 ("orb", (795, 12, 985, 178), (890, 96), 0.15), ("bomb", (72, 178, 208, 362), (118, 280), 0.16), ("missile", (278, 236, 514, 328), (370, 283), 0.17),
                                 ("barrel", (558, 178, 742, 372), (612, 310), 0.2), ("box", (798, 222, 980, 356), (888, 290), 0.24), ("grenade", (70, 396, 188, 518), (118, 460), 0.1),
                                 ("acid", (270, 398, 494, 512), (345, 470), 0.15), ("dust0", (50, 576, 220, 648), (125, 642), 0.2), ("dust1", (250, 552, 502, 648), (375, 642), 0.2),
                                 ("sand0", (546, 568, 738, 648), (640, 640), 0.2), ("sand1", (766, 540, 998, 652), (880, 646), 0.2)):
        k.cut(name, s, box, f, middle)
    colour, alpha = s                                       # the bolt from the sky: the drawn one turned upright
    box = (slice(388, 520), slice(528, 754))
    upright = np.rot90(colour[box], 1, (0, 1)), np.rot90(alpha[box], 1, (0, 1))
    k.cut("lightning", upright, (0, 0, 132, 226), 0.27, (66, 222))
    return k


def heroes():
    """The four from behind, for the last scene: at rest, and with a fist in the air."""
    k, s = Kind(3), sheet("finale-heroes")
    for name, x0, x1, middle in (("marco", 15, 240, 133), ("eri", 285, 470, 374), ("tarma", 520, 712, 616), ("fio", 775, 960, 863)):
        k.cut(name, s, (x0, 4, x1, 326), 0.235, (middle, 320))
    for name, x0, x1, middle in (("marco_up", 22, 226, 119), ("eri_up", 270, 458, 361), ("tarma_up", 508, 712, 607), ("fio_up", 765, 950, 860)):
        k.cut(name, s, (x0, 338, x1, 680), 0.235, (middle, 675))
    return k


def sparks():
    """Fireworks: three colours, each in six pictures from the burst to the last falling lights."""
    k = Kind(3)
    rng = np.random.default_rng(8)
    for name, bright, dim in (("gold", "#ffd870", "#e07020"), ("sea", "#80fff0", "#1880c0"), ("rose", "#ffa0d8", "#b02890")):
        ways = [(a + rng.uniform(-0.09, 0.09), r) for r, n in ((1.0, 20), (0.66, 13), (0.34, 8)) for a in np.arange(n) * 2 * np.pi / n]
        tint = [np.array([int(c[i:i + 2], 16) / 255 for i in (1, 3, 5)]) for c in (bright, dim)]
        for step, (reach, tail, fall) in enumerate(((7, 4, 0), (20, 9, 0), (32, 11, 1), (40, 9, 4), (43, 5, 9), (44, 2, 15))):
            c, s = np.zeros((112, 96, 3), np.float32), np.zeros((112, 96), bool)
            for i, (a, r) in enumerate(ways):
                if step >= 4 and (i + step) % (6 - step + 1) == 0:
                    continue
                for t in np.linspace(tail, 0, 2 * tail + 1):
                    d = max(0.0, reach - t) * r
                    x, y = 48 + np.cos(a) * d, 48 + np.sin(a) * d + fall * (0.5 + 0.5 * d / 44)
                    mix = min(1.0, t / tail * 0.8 + step * 0.12)
                    colour = (np.ones(3) * 0.75 + tint[0] * 0.25 if t < 1.5 and step < 4 else tint[0] * (1 - mix) + tint[1] * mix)
                    size = 2 if t < 2 and step < 4 else 1
                    c[int(y):int(y) + size, int(x):int(x) + size] = colour
                    s[int(y):int(y) + size, int(x):int(x) + size] = True
            k.add(f"{name}{step}", c, s, 48, 48)
    return k


def racer():
    """The golden car: on its wheels, with the launchers up, on its legs, and slammed down."""
    k, s = Kind(3), sheet("boss-racer")
    for name, box, middle in (("drive", (20, 80, 515, 268), (265, 257)), ("brake", (565, 30, 1080, 276), (812, 264)),
                              ("lifted", (15, 330, 520, 705), (265, 691)), ("slammed", (545, 380, 1100, 705), (815, 691))):
        k.cut(name, s, box, 0.30, middle)
    return k


for make, picture in ((falcon, "boss-falcon"), (android, "enemy-android"), (kraken, "boss-kraken"), (tentacle, "boss-kraken"), (serpent, "boss-serpent"), (scorpion, "boss-scorpion"),
                      (giant, "boss-giant"), (genie, "boss-genie"), (guard, "enemy-guard"), (machines, "enemy-machines"), (things, "enemy-things"),
                      (heroes, "finale-heroes"), (sparks, "finale-heroes"), (racer, "boss-racer")):
    if (ART / f"{picture}.png").exists():
        KINDS[make.__name__] = make()
