"""Mission 6, last part: the pad of the Burj Al Arab, high over the sea. The camera stops at 0x140, where the last ship counts from."""
import art
from burj import KEY, bolt, far                         # noqa: F401
from kit2 import *
from paint import Scene

NAME, WIDTH = "helipad", 640
CABIN, CABIN_AT = 328, WALL + 16                           # the part from x 320 to 496 that the ship breaks lies in rows 8 to 14, from y 128
PLACES = [(4, 8), (16, 0), (16, 8), (28, 0), (28, 8)]      # where the game looks for its five pictures, in cells of the piece at 0xA814A
TUNE = 0x2B
AFTER = bytes.fromhex("0028000cffa0000000000010")          # the camera may go back again: the ship falls farther left


def main():
    s = Scene(WIDTH + 192 * len(PLACES), 288, 91)
    s.poly([(0, 0), (54, 0), (20, WALL), (0, WALL)], "#dce0f0", 4, texture="grain", amount=0.05); s.poly([(54, 0), (74, 0), (32, WALL), (20, WALL)], "#a8b4d8", 3)
    railing(s, 30, WIDTH, y=WALL, colour="#a0a8c4", h=14)
    for i in range(9):
        x, c = 66 + i * 70, ("#ff5050", "#60ff90")[i % 2]
        s.rect(x, WALL - 18, 6, 6, c, 16, light=c, glow=1.3, blink=0b0011 if i % 2 else 0b1100)
    wind_sock(s, 92, WALL + 4, 66)
    ground(s, 0, WIDTH, "#7c84a0", kerb="#505878", low="#141c3c", glow="#ff6060", tile=70)
    cx = 400
    s.ellipse(cx, 238, 190, 21, "#f0e070"); s.ellipse(cx, 238, 180, 18.5, "#747c98", texture="stone", amount=0.12)
    s.poly([(cx - 52, 227), (cx - 36, 227), (cx - 46, 250), (cx - 64, 250)], "#f4f4f0"); s.poly([(cx + 36, 227), (cx + 52, 227), (cx + 64, 250), (cx + 46, 250)], "#f4f4f0")
    s.poly([(cx - 40, 235), (cx + 40, 235), (cx + 42, 241), (cx - 42, 241)], "#f4f4f0")
    for i in range(26):
        x, y = between(s, 0, WIDTH), between(s, 218, 258)
        s.ellipse(x, y, between(s, 8, 26), between(s, 1, 2.2), "#a0acd0", light="#203060", glow=0.5)
    for i in range(len(PLACES)):                            # the same place, more and more broken, beside the map
        for a in (s.colour, s.depth, s.light, s.blinks, s.solid, s.raw, s.pools):
            a[:, WIDTH + 192 * i:WIDTH + 192 * i + 176] = a[:, 320:496]
        x = WIDTH + 192 * i + CABIN - 320
        soot(s, x + 70, CABIN_AT + 4, 60 + 5 * i, 12 + i, 0.3 + 0.08 * i)
        art.stand(s, ("cabin", "cabin broken", "cabin broken", "cabin ruin", "cabin ruin")[i], x, CABIN_AT, 0.36, depth=6)
        for k in range((3, 0, 3, 0, 3)[i]):
            soot(s, x + 24 + 38 * k, CABIN_AT - (34 if i < 3 else 14), 20, 16, 0.75)
    soot(s, CABIN + 64, CABIN_AT + 3, 66, 6, 0.35)
    art.stand(s, "cabin", CABIN, CABIN_AT, 0.36, depth=6)
    return s


def pieces(cells, terrain, rows):
    """The map piece of the original's old house, 39 x 15 cells, with the cabin in it: (cells, terrain)."""
    out, ground = [0] * (39 * 15), [0] * (39 * 15)
    for i, (cx, cy) in enumerate(PLACES):
        for c in range(11):
            for r in range(7):
                out[(cx + c) * 15 + cy + r] = cells[((WIDTH + 192 * i) // 16 + c) * rows + 8 + r]
                ground[(cx + c) * 15 + cy + r] = terrain[(20 + c) * rows + 8 + r]
    return out, ground


PLATFORMS = []
