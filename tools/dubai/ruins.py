"""Mission 4, first part: the city that the storm has uncovered, on the way to Jebel Ali."""
import art
from kit2 import *
from paint import Scene

NAME, WIDTH = "ruins", 2304
KEY = dict(key="#fff0cc", ambient="#a07070", shadow=0.52, bloom=0.4, edge=0.32)


def far():
    return art.far(NAME, [287, 289], scale=0.62)


def main():
    s = Scene(WIDTH, 288, 153)
    # 0-600 the gate of the city
    dune(s, -80, 240, 150)
    x = art.stand(s, "temple gate", 150, WALL + 5, 0.86)
    x = art.stand(s, "pillars", x + 30, WALL + 5, 0.92)
    # 600-1130 a wall, and the guardian
    x = art.stand(s, "city wall", 610, WALL + 5, 0.92)
    slab(s, 624, 128, 220, "#d8a868", 7)
    x = art.stand(s, "falcon statue", x + 24, WALL + 5, 0.72)
    slab(s, 880, 176, 120, "#d8a868", 6)
    # 1060-1600 the diggers
    x = art.stand(s, "dig", x + 40, WALL + 6, 0.98)
    slab(s, 1070, 152, 110, "#a07838", 6)
    x = art.stand(s, "falcon head", x + 4, WALL + 8, 0.98)
    crate(s, 1036, WALL + 14, 24, "#a08c5c"); drum(s, 1340, WALL + 14, "#c09030")
    # 1520-2304 the well, the lost aircraft and the dome with the light
    x = art.stand(s, "old well", 1530, WALL + 6, 0.95)
    x = art.stand(s, "aircraft", x + 2, WALL + 8, 0.95)
    slab(s, 1760, 160, 120, "#c8c0b0", 5)
    art.stand(s, "dome", x + 22, WALL + 5, 0.98)
    dune(s, 2180, 2420, 170)
    sand(s, 0, WIDTH, "#e8b068", "#b06c38")
    for x in range(30, WIDTH, 230):                      # slabs of an old road, half under the sand
        at = x + between(s, 0, 90)
        for k in range(int(s.rng.integers(2, 5))):
            s.poly([(at + k * 26, 232), (at + k * 26 + 23, 232), (at + k * 26 + 26, 241), (at + k * 26 + 1, 241)], mix("#d8b480", "#a07848", s.rng.random() * 0.5), 8, texture="stone", amount=0.2)
    for i in range(90):
        x, y = between(s, 0, WIDTH), between(s, 214, 284)
        s.ellipse(x, y, between(s, 1, 3.4), between(s, 0.8, 2), pick(s, "#b08050", "#d0a068", "#8c6040"), 20)
    rubble(s, 590, WALL + 14, 60, 24, ("#d8b080", "#b08858", "#e8c898")); rubble(s, 1500, WALL + 14, 70, 26, ("#d8b080", "#b08858", "#e8c898"))
    soot(s, 1290, 238, 90, 22, 0.45); soot(s, 1850, 240, 90, 22, 0.45)
    return s


PLATFORMS = [(624, 844, 128), (880, 1000, 176), (1070, 1180, 152), (1760, 1880, 160)]
