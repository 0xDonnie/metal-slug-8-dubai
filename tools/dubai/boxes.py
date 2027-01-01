"""Where the new actors can be hit and where they hurt: x, y (up from the anchor), width, height, facing left. Read by dubai_actors.cpp."""
import struct

ENEMY = 0x0202                 # class and list of the original's machines


def hurt(*boxes):
    return struct.pack(">H", ENEMY) + b"".join(struct.pack(">4h", *b) for b in boxes) + b"\x80\x00"


def hits(x, y, w, h, damage=6):
    """One box, against players."""
    return struct.pack(">4h4H", x, y, w, h, 1, 0, damage, 0xFFFF)


BOXES = {
    "half": struct.pack(">64H", *[0x80] * 64),            # damage out of 0x100, for every kind of shot
    # who can be hit
    "soldier": hurt((-10, 0, 20, 40)), "guarded": hurt((-20, 0, 34, 44)), "airman": hurt((-14, -20, 28, 42)),
    "drone": hurt((-28, -14, 56, 28)), "dog": hurt((-26, 0, 52, 32)), "tank": hurt((-46, 4, 92, 48)),
    "falcon": hurt((-52, -14, 96, 34)), "falcon_low": hurt((-56, -24, 104, 56)),
    "kraken_shut": hurt((-72, 0, 136, 104)), "kraken_open": hurt((-78, 0, 142, 110)), "tentacle": hurt((-14, 0, 30, 124)),
    "serpent_head": hurt((-40, -26, 80, 52)), "car_hull": hurt((-32, -18, 64, 36)),
    "scorpion_hull": hurt((-72, 8, 140, 76), (60, 50, 44, 60)),
    "giant": hurt((-52, 0, 104, 132)), "giant_bent": hurt((-60, 0, 120, 100)),
    "genie": hurt((-44, -40, 88, 100)), "genie_core": hurt((-52, -50, 104, 112)),
    "racer": hurt((-62, 0, 124, 44)), "racer_up": hurt((-58, 0, 116, 84)),
    "soft": hurt((-14, -10, 28, 20)), "crate_hull": hurt((-18, -12, 36, 24)),
    # what hurts
    "sabre": hits(-44, 4, 36, 36), "teeth": hits(-26, 4, 24, 22), "hull": hits(-40, 4, 30, 22), "talons": hits(-34, -36, 56, 44),
    "tentacle_up": hits(-12, 0, 24, 110), "tentacle_down": hits(-52, 0, 60, 34), "kraken_body": hits(-54, 0, 100, 60),
    "car": hits(-26, -12, 52, 24), "claw": hits(-112, 14, 52, 40), "scorpion_out": hits(-50, 0, 100, 60), "scorpion_body": hits(-34, 16, 70, 34),
    "hammer": hits(-120, 0, 66, 60), "giant_feet": hits(-24, 0, 48, 40),
    "ram": hits(-62, 0, 44, 28), "slam": hits(-60, 0, 120, 34),
    "small": hits(-6, -4, 12, 8), "ball": hits(-9, -9, 18, 18), "barrel": hits(-10, -10, 20, 20), "crate": hits(-16, -12, 32, 24),
    "blast": hits(-20, -12, 40, 36), "column": hits(-12, 0, 24, 224), "ripple": hits(-10, 0, 20, 14),
}
