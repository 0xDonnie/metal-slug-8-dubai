"""Mission 3, first part: the metro station above the lakes, at night in the rain."""
import art
from kit2 import *
from paint import Scene

NAME, WIDTH = "metro", 2560
KEY = dict(key="#c8d8f0", ambient="#4c4c80", shadow=0.6, bloom=0.85, edge=0.36)


def far():
    return art.far(NAME, [286, 288], scale=0.6, light=0.72, same=True)


def main():
    s = Scene(WIDTH, 288, 143)
    # 0-620 the entrance
    x = art.stand(s, "ticket gates", 60, WALL + 4, 0.98)
    x = art.stand(s, "vending", x + 14, WALL + 4, 0.98)
    art.stand(s, "glass lift", x + 24, WALL + 4, 0.95)
    sign(s, 176, 66, "محطة المترو", 13, light="#ffffff", back="#241c50", second="DMCC METRO", second_light="#40ffd8", anchor="m", depth=20, frame="#ff60c0")
    slab(s, 300, 136, 180, "#8088a8", 6, glow="#ff60c0")
    # 660-1260 up to the gallery, and the train that never left
    x = art.stand(s, "escalator", 690, WALL + 4, 0.98)
    slab(s, 838, 112, 120, "#8088a8", 6, glow="#40ffd8")
    art.stand(s, "carriage", x + 6, WALL + 8, 0.98)
    slab(s, 1000, 144, 250, "#c8c4cc", 5, glow="#ff9050")
    # 1340-1900 the cafe and the barricade
    x = art.stand(s, "station cafe", 1360, WALL + 4, 0.98)
    x = art.stand(s, "barricade", x + 20, WALL + 6, 0.98)
    slab(s, 1366, 144, 170, "#c8a060", 6, glow="#40ffd8")
    slab(s, 1580, 152, 110, "#80786c", 6)
    crate(s, 1790, WALL + 14, 24); crate(s, 1816, WALL + 14, 24, "#505878"); holes(s, 1370, 130, 1780, 200, 12)
    # 1860-2560 the great arch above the tracks
    x = art.stand(s, "track wagon", 1862, WALL + 8, 0.98)
    x = art.stand(s, "clock arch", x + 10, WALL + 4, 1.0)
    slab(s, 1872, 144, 150, "#c88828", 6, glow="#ffb040")
    slab(s, 2250, 112, 150, "#d0a860", 6, glow="#40ffd8")
    art.stand(s, "vending", x + 10, WALL + 4, 0.98, mirror=True)
    marble(s, 0, WIDTH, "#7c84a4", "#4c5078", "#e0b060")
    for x in range(60, WIDTH, 150):
        s.add_light(x, 232, 70, 22, pick(s, "#40ffd8", "#ff60a0", "#a070ff", "#ffb060"), 0.45)
    for i in range(46):                                  # the roof leaks
        x, y = between(s, 0, WIDTH), between(s, 218, 258)
        s.ellipse(x, y, between(s, 8, 26), between(s, 1, 2.2), "#8cb0d0", light=pick(s, "#208070", "#802850", "#404090"), glow=0.35)
    soot(s, 1150, 238, 100, 22, 0.5); soot(s, 1700, 238, 90, 22, 0.45); cracks(s, 900, 1900, 14)
    rubble(s, 1330, WALL + 14, 70, 24, ("#8088a8", "#50587c", "#a0a8c0"))
    return s


PLATFORMS = [(300, 480, 136), (838, 958, 112), (1000, 1250, 144), (1366, 1536, 144), (1580, 1690, 152), (1872, 2022, 144), (2250, 2400, 112)]
