"""Mission 5, first part: inside the factory where the androids are built."""
import art
from kit2 import *
from paint import Scene

NAME, WIDTH = "factory", 2816
KEY = dict(key="#ffdcb0", ambient="#44546c", shadow=0.62, bloom=0.8, edge=0.36)


def far():
    return art.far(NAME, [312, 296], scale=0.6, light=0.66, same=True)


def belt(s, x, y, w, glow="#40e0e0"):
    """A conveyor belt to walk on, with rollers."""
    s.rect(x, y, w, 4, "#40444c", 28, texture="streaks", amount=0.2)
    s.rect(x, y + 4, w, 9, "#c88828", 26, texture="streaks", amount=0.25)
    for i in range(int(w / 14)):
        s.ellipse(x + 7 + i * 14, y + 8.5, 3.4, 3.4, "#2c3038", 28)
        s.ellipse(x + 7 + i * 14, y + 8.5, 1.2, 1.2, "#a0a8b0", 29)
    s.rect(x, y + 13, w, 1.5, glow, light=glow, glow=0.7)


def legs(s, x, y, w):
    for at in range(int(x) + 8, int(x + w), 64):
        s.rect(at, y + 14, 7, WALL + 6 - y - 14, "#5c5450", 12, texture="streaks", amount=0.3)


def main():
    s = Scene(WIDTH, 288, 163)
    # 0-620 the gate, and the first machine
    x = art.stand(s, "steel gate", 40, WALL + 4, 0.98)
    sign(s, 152, 70, "مصنع الروبوتات", 13, light="#ffd060", back="#201c20", second="ROBOT WORKS 21", second_light="#60f0ff", anchor="m", depth=20, frame="#ffb040")
    x = art.stand(s, "cabins", x + 20, WALL + 4, 0.98)
    belt(s, 300, 136, 200)
    drum(s, 284, WALL + 12); barrier(s, 540, WALL + 14)
    # 560-1100 arms along a belt
    x = art.stand(s, "robot arm", 590, WALL + 4, 0.95)
    x = art.stand(s, "press", x + 8, WALL + 4, 0.95)
    art.stand(s, "robot arm", x + 8, WALL + 4, 0.95, mirror=True)
    legs(s, 640, 160, 120); belt(s, 640, 160, 120); belt(s, 980, 152, 150); legs(s, 980, 152, 150)
    # 1160-1700 the store of parts
    x = art.stand(s, "rack", 1170, WALL + 4, 0.98)
    x = art.stand(s, "forklift", x + 8, WALL + 6, 0.98)
    slab(s, 1172, 104, 240, "#b87828", 6, rail="#d8a040"); slab(s, 1172, 152, 240, "#b87828", 6)
    crate(s, 1610, WALL + 14, 26, "#7c8090", "#ffc040"); crate(s, 1637, WALL + 14, 26, "#7c8090", "#ffc040"); crate(s, 1622, WALL - 12, 26, "#7c8090", "#ffc040")
    slab(s, 1470, 128, 110, "#8c8c88", glow="#ffb040")
    # 1690-2260 heat: the furnace and the big fan
    x = art.stand(s, "furnace", 1690, WALL + 4, 0.98)
    x = art.stand(s, "fan", x + 12, WALL + 4, 0.98)
    pipeline(s, 1660, 2160, 150, 7, "#c86838", 24, legs=170, band="#e0b040")
    generator(s, 2130, WALL + 12, "#a08040", "#60f0ff")
    # 2170-2816 the last test, under the eyes of the control room
    x = art.stand(s, "test chamber", 2180, WALL + 4, 0.98)
    x = art.stand(s, "control room", x + 14, WALL + 4, 0.98)
    art.stand(s, "test chamber", x + 14, WALL + 4, 0.98, mirror=True)
    slab(s, 2360, 144, 128, "#c88828", 7, glow="#60f0ff")
    s.column(2752, 0, 40, WALL + 6, "#706c70", 12, bulge=16, metal=0.5)
    for y in range(20, 200, 30):
        s.rect(2752, y, 40, 5, "#e0a030", 30)
    ground(s, 0, WIDTH, "#6c7078", kerb="#c08830", low="#28282c", tile=96, texture="streaks", rough=0.2, glow="#40e0e0")
    for at in range(0, WIDTH, 24):                       # yellow and black along the edge
        s.poly([(at, 264), (at + 12, 264), (at + 6, 268), (at - 6, 268)], "#202024", 36)
    for x in range(90, WIDTH, 210):
        s.add_light(x, 234, 90, 22, pick(s, "#ff9040", "#40e0e0", "#ffb060"), 0.4)
    for i in range(24):
        s.ellipse(between(s, 0, WIDTH), between(s, 222, 256), between(s, 12, 30), between(s, 1.2, 3), mix("#30343c", "#6090a0", s.rng.random() * 0.4))
    soot(s, 560, 238, 90, 22, 0.5); soot(s, 1400, 238, 90, 22, 0.4); soot(s, 2140, 238, 100, 22, 0.5)
    cable(s, 0, 40, 560, 34, 18); cable(s, 560, 34, 1160, 40, 20, bulbs=("#ffb040",)); cable(s, 1160, 40, 1700, 34, 18); cable(s, 1700, 34, 2300, 40, 20, bulbs=("#60f0ff",)); cable(s, 2300, 40, 2760, 34, 16)
    return s


PLATFORMS = [(300, 500, 136), (640, 760, 160), (980, 1130, 152), (1172, 1412, 104), (1172, 1412, 152), (1470, 1580, 128), (1660, 2160, 144), (2360, 2488, 144)]
