"""Who waits where. The commands are those of the original's event scripts, "Mission event scripts" in docs/reconstruction.md."""
import struct

RIGHT, LEFT = 0x160, -0x20
HEAVY, SHOTGUN, ROCKETS, FLAME, LASER = range(5)             # the weapons among the items
ALWAYS = 0x0A00
QUICK = False
CAMELS = (0, 3, 8, 10)                                       # the maps with camels: only there the Bedouins live (by design)


# The new ones of src/recomp/dubai_actors.cpp: all behind one entry of the pointer table, which was the original's bomber.
NEW = 0x0550
FALCON, KRAKEN, SERPENT, SCORPION, GIANT, GENIE, RIFLE, BLADE, SHIELD, JET, ROCKET, DRONE, DOG, HOVER, PARTY, RACER = range(16)


class Script:
    def __init__(self, rom, index):
        self.rom, self.index, self.out, self.last, self.shut = rom, index, bytearray(), 0, False

    def raw(self, command, *words):
        self.out += struct.pack(f">BB{len(words)}H", command, 2 + 2 * len(words), *(w & 0xFFFF for w in words))

    # ---- waiting ----
    def at(self, progress):
        assert progress >= self.last, (progress, self.last)
        self.last = progress
        self.raw(0, progress, 0xFFFF)

    def pause(self, frames):
        self.raw(1, frames)

    def cleared(self, left=0):
        """Until no more than so many enemies are left."""
        self.raw(2, 0x0900 if left == 0 else 0x0902, left if left == 0 else left + 1)

    def hold(self, progress):
        """The camera goes no farther than here until go()."""
        if QUICK and progress in (0xDC0, 0x8C0):            # only the last fight, at the start of the map
            self.out, self.last, progress = bytearray(), 0, 0x40
        self.last, self.shut = max(progress, self.last), True
        self.raw(0, progress, progress, 0x8000, 0x8000, 0x8000, 0x8000)
        self.raw(0, progress, 0xFFFF)

    def go(self):
        self.shut = False
        if QUICK:
            return
        self.raw(12)
        self.raw(7, 0x090C, 0x043C, 0, 0, 0x5A)

    def fight(self, progress, who, count, *more, together=4, every=0x1C, last=0x50):
        """The way is shut until everybody here is beaten, as so often in the original. `more`: others who come in between."""
        self.hold(progress)
        self.repeat(every, progress + 0x10, count, together, who)
        for one in more:
            self.pause(0x50)
            one()
        self.pause(max(last, every * count - 0x50 * len(more)))
        self.cleared()
        self.go()

    # ---- somebody ----
    def spawn(self, flags, kind, x, y, *more):
        self.raw(7, flags, kind, x, y, *more)

    def new(self, role, side=1, kind=0, y=0x40, x=None, flags=0x0008):
        x = (RIGHT if side > 0 else LEFT) if x is None else x
        self.spawn(flags, NEW, x, y, role, 0 if side > 0 else 1, kind)

    # Mostly the original's rebels, who stay: three to one android, for dogs and drones are machines too.
    def mostly(self, rebel, android):
        self.one_of(rebel, rebel, rebel, android)

    def swordsman(self, side=1):
        self.mostly(lambda: self.old_swordsman(side), lambda: self.new(BLADE, side))

    def chief(self, side=1, many=3):                        # the man with the turban: shouts while his Bedouins live, then draws his sabre
        for k in range(many):
            self.old_swordsman(side, group=6, x=(RIGHT + 0x18 * k) if side > 0 else LEFT - 0x18 * k)
        self.spawn(0x0008, 0x0228, RIGHT if side > 0 else LEFT, 0x40, 0, 0x48 if side > 0 else 0, 1, 0xFFFF, 0, 0, 0x012C, 6, 0, 0)

    def caravan(self):                                      # his covered waggon, as in the original's first mission: only where the camera waits
        self.spawn(0x0708, 0x0404, 0x170, 0x40, 0, 0x78, 0, 0x1E)
        for far in (0x78, 0x60, 0x48):
            self.pause(0x0A)
            self.spawn(0x0608, 0x0514, RIGHT, 0x40, 0, 0, 1, far, 0, 0, 0)
        self.pause(0x1E)
        self.spawn(0x0008, 0x022C, 0x150, 0x40, 0, 0x40, 1, 1, 3, 2, 0x012C, 6, 0, 0)

    def miners(self, until, many=3, item=None, y=0x50):      # at work on a building site; they run when the camera is at `until`, one has something to give
        for k in range(many):
            self.spawn(0x0908, 0x0178, RIGHT + 0x1C * k, y, k & 1, until, (0xFC00, 0xFA00, 0xFB00)[k % 3])
        if item is not None:
            self.spawn(0x0908, 0x017C, RIGHT + 0x0E, y, 0, 0xFC00, item)

    def climber(self, x=0x150, y=0xC0):                     # from a roof: a rebel, an android, a robot dog
        self.one_of(*[lambda: self.old_climber(x, y)] * 4, lambda: self.new(RIFLE, x=x, kind=2), lambda: self.new(DOG, x=x, kind=2))

    def soldier(self, side=1):
        self.mostly(lambda: self.old_soldier(side), lambda: self.new(RIFLE, side))

    def rocket(self, side=1):
        self.mostly(lambda: self.old_rocket(side), lambda: self.new(ROCKET, side))

    def shield(self, side=1):
        if self.shut and side > 0:                          # the original's man waits outside the screen for the camera to come: never where it stands still
            return self.one_of(lambda: self.old_shield(-1), lambda: self.new(SHIELD, side))
        self.mostly(lambda: self.old_shield(side), lambda: self.new(SHIELD, side))

    def dog(self, side=1):
        self.new(DOG, side)

    def jet(self, side=1):
        self.new(JET, side)

    def drone(self, side=1):
        self.new(DRONE, side)

    def drones(self, many=4):                               # one behind the other, in a wave across the screen
        for k in range(many):
            self.new(DRONE, x=RIGHT + 0x40 * k, kind=1)

    def jeep(self):
        self.new(HOVER)

    def tank(self, side=1):
        self.one_of(lambda: self.old_tank(side), lambda: self.new(HOVER, side))

    def brown_tank(self):
        self.new(HOVER, kind=1)

    def boss(self, role, last=True):
        """One of the new bosses: something useful comes now and then until it is beaten, then the mission is over."""
        self.new(role, flags=0x0009)
        self.repeat(0x04B0, 0x1000, 12, 4, lambda: self.one_of(*(
            lambda item=item, side=side: self.spawn(0x0908, 0x03A0, RIGHT if side else LEFT, 0x40, 1 if side else 2, 0, 0 if side else 1, item, 0x258)
            for item in (0, 2) for side in (0, 1))))
        self.pause(0x80)
        way_out(self, last)

    def old_swordsman(self, side=1, y=0x40, group=0, x=None):    # the Bedouins of the first mission's market
        if self.index not in CAMELS:
            return self.old_soldier(side, y)
        self.spawn(group << 8 | 0x000A, 0x00C8, x if x is not None else RIGHT if side > 0 else LEFT, y, 1 if side > 0 else 0, 0, 0, 0, 0xB4)

    def old_climber(self, x=0x150, y=0xC0):                     # jumps down from a roof
        if self.index not in CAMELS:
            return self.spawn(0x0008, 0x03D4, x, y, 0, 0x0F, 0x3C, 0x012C, 0, 0)
        self.spawn(0x0009, 0x00C8, x, y, 1, 1)

    def old_soldier(self, side=1, y=0x40, kind=0, wait=0x1E, again=0x5A):
        self.spawn(0x0008, 0x03C4, RIGHT if side > 0 else LEFT, y, 0, wait, again, 0x0096, 1, 0)

    def old_rocket(self, side=1, y=0x48, walk=0x60, again=0x3C):
        self.spawn(0x0208, 0x04F8, RIGHT if side > 0 else LEFT, y, walk, 0, again, 2, 0, 0)

    def old_shield(self, side=1, y=0x58):
        if side > 0:
            self.spawn(0x0008, 0x00B8, RIGHT, y, 0, 0, 0xFFFF, 0)
        else:
            self.spawn(0x0008, 0x03D8, -0x30, 0x40, 1, 0x5A, 0x78, 0xFFFF, 1, 0)

    def grenadier(self, x=0x120, y=0x110):                  # comes down by parachute
        self.spawn(0x0008, 0x0294, x, y, 1, 0, 0, 0)

    def camel(self):
        self.spawn(0x0009, 0x03F8, RIGHT, 0x40, 1, 0, 3, 0x118, 0)

    def riders(self, until, count=3):                       # Bedouins on camels, one after the other
        self.repeat(0x50, until, count, 3, self.camel)

    def old_jeep(self):                                         # with rockets
        self.spawn(0x000B, 0x04F0, RIGHT, 0x60, 0, 0x118, 1, 0x30, 0x110)

    def old_tank(self, side=1):
        self.spawn(0x0209, 0x006C, RIGHT if side > 0 else -0x40, 0x48, 2 if side > 0 else 0, 1, 0)

    def old_brown_tank(self):                                   # comes no nearer by itself: not where the camera waits
        self.spawn(0x000A, 0x000C, RIGHT, 0x58, 1, 0, 0, 0, 6, 0x258)

    def cannon(self):                                       # a slow heavy one
        self.spawn(0x000B, 0x0018, RIGHT, 0x58, 1, 0, 1, 0xFFFF, 0x258)

    def fortress(self):                                     # as high as a house
        self.spawn(0x0009, 0x025C, RIGHT, 0x58, 1, 0x100, 0x100)

    def helicopter(self, side=1, y=0x70):
        self.spawn(0x0708, 0x0230 if side > 0 else 0x0234, RIGHT if side > 0 else LEFT, y, 0x0B, 0, 0xFFFF, 6)

    def flyer(self, y=0x80):                                # a black hover craft
        self.spawn(0x0008, 0x02DC, RIGHT, y, 0, 0x0D, 0xB4, 0x10, 3, 0x1A, 0x80)

    def choppers(self, many=4):                             # a chain of small helicopters
        self.spawn(0x000E, 0x0238, RIGHT, 0xC8, 0x0C, 0, many)

    def bomb(self, x=0x140):                                # a parachute with a weapon: x of the screen
        self.spawn(0x0908, 0x03AC, x, 0xE0, 1, 1, 0x6E, 0x2A, 0x384, 0)

    def camp(self, x=0x150):                                # soldiers round a fire
        self.spawn(0x0908, 0x010C, x, 0x40)

    def townsfolk(self, x=0x150):
        self.spawn(0x0908, 0x0244, x, 0x40, 0, 0x40, 0xB4)

    def runner(self, x=0x150):
        self.spawn(0x0908, 0x0258, x, 0x40, 0x50)

    def slug(self):                                         # the tank to ride
        self.spawn(0x0908, 0x03B4, RIGHT + 0x10, 0x40)

    def ridden_camel(self):
        self.spawn(0x0908, 0x03B8, RIGHT + 0x10, 0x40)

    def walker_suit(self):
        self.spawn(0x0908, 0x03BC, RIGHT, 0x58)

    def prisoner(self, item, y=0x40, x=RIGHT, stay=0x0708):
        self.spawn(0x0908, 0x0394, x, y, 0, 0, 0, item, stay)

    def crate(self, item, y=0x60, x=RIGHT, stay=0x0708):
        self.spawn(0x0908, 0x0288, x, y, item, stay)

    def repeat(self, every, until, count, together, who):
        """The same again every so many frames, until the camera is at `until`, never more than `together` at a time."""
        self.raw(8, 0, every, until, count, ALWAYS)
        self.raw(11, 0x0902, together)
        who()

    def one_of(self, *whos):
        self.raw(10)
        for who in whos:
            who()
        self.raw(4)

    def end(self):
        self.raw(3)


def copy(e, first, last, shift=0):
    """Commands of the original from address to address; shift moves waits and places, in pixels."""
    at = first
    while at < last:
        command, size = e.rom.b(at), e.rom.b(at + 1)
        words = [e.rom.w(at + i) for i in range(2, size, 2)]
        if command == 0:
            words[0] += shift
            if words[1] != 0xFFFF:
                words[1] += shift
        elif command in (8, 17):
            words[2] += shift
        elif command == 7 and not words[0] & 8:
            words[2] += shift
        e.raw(command, *words)
        at += size
    assert at == last


def supplies(e, wait=0x04B0, times=12):
    """During a boss: a prisoner with something useful, again and again."""
    for _ in range(times):
        e.pause(wait)
        e.one_of(*(lambda item=item, side=side: e.spawn(0x0908, 0x03A0, RIGHT if side else LEFT, 0x40, 1 if side else 2, 0, 0 if side else 1, item, 0x258)
                   for item in (0, 2) for side in (0, 1)))


def downtown(e):
    e.at(0x10); e.townsfolk(0x130); e.crate(0x18, 0x60)
    e.at(0x58); e.repeat(0x24, 0x120, 5, 2, e.swordsman)
    e.at(0xF8); e.prisoner(HEAVY)
    e.at(0x130); e.runner(); e.soldier(); e.climber()
    e.at(0x1A0); e.camel()
    e.fight(0x1E0, e.soldier, 8, lambda: e.climber(0x120, 0xC0), lambda: e.soldier(-1), e.dog)
    e.at(0x1F0); e.crate(ROCKETS)
    e.at(0x260); e.climber(); e.climber(0x120, 0xB0)
    e.at(0x2C0); e.prisoner(0x06)
    e.hold(0x330); e.rocket(); e.repeat(0x20, 0x340, 9, 4, e.swordsman); e.pause(0x90); e.camel(); e.pause(0xA0); e.cleared(); e.go()
    e.at(0x3A0); e.crate(0x1C, 0x60)
    e.at(0x3C0); e.ridden_camel()
    e.at(0x420); e.repeat(0x20, 0x540, 8, 3, e.soldier)
    e.at(0x480); e.soldier(-1); e.jeep()
    e.at(0x560); e.prisoner(SHOTGUN)
    e.fight(0x588, e.swordsman, 8, e.shield, lambda: e.shield(-1), e.rocket)
    e.at(0x5C0); e.crate(SHOTGUN)
    e.at(0x640); e.grenadier(); e.grenadier(0xB0, 0x120)
    e.hold(0x6D0); e.tank(); e.climber(); e.climber(0x100, 0xB0); e.repeat(0x20, 0x6E0, 9, 3, e.soldier); e.pause(0x140); e.cleared(); e.go()
    e.at(0x6F0); e.miners(0x760)
    e.at(0x740); e.brown_tank(); e.crate(0x1C, 0x60); e.prisoner(FLAME)
    e.at(0x770); e.miners(0x7E0, 2, 0x29); e.miners(0x800, 3, y=0xA0)
    e.at(0x7C0); e.repeat(0x20, 0x8C0, 7, 3, e.swordsman); e.jet()
    e.at(0x840); e.miners(0x8A0, 3, 0x2A)
    e.at(0x880); e.climber(); e.climber(0x130, 0xA0); e.prisoner(0x06, 0xA0)
    e.fight(0x928, e.soldier, 9, e.camel, lambda: e.climber(0x110, 0xC0), e.jet)
    e.at(0xA00); e.climber(); e.rocket(-1)
    e.at(0xA80); e.dog(); e.prisoner(HEAVY)
    e.at(0xAC0); e.repeat(0x20, 0xB18, 6, 3, e.swordsman)
    e.hold(0xB28); e.caravan(); e.pause(0x100); e.camel(); e.pause(0x60); e.cleared(); e.go()
    e.at(0xB40); e.prisoner(0x06)
    e.hold(0xC40); e.drones(3); e.pause(0x40); e.cleared(); e.go()
    e.at(0xCE0); e.crate(0x1C, 0x60); e.crate(0x18, 0x60, RIGHT + 0x20)
    e.hold(0xDC0); e.cleared(); e.go()
    e.boss(FALCON)


def demo_downtown(e):
    """For the attract sequence: its recorded player knows nothing of this map, so the rebels come one by one."""
    e.at(0x10); e.townsfolk(0x130); e.crate(0x18, 0x60)
    e.at(0x40); e.camel()
    e.at(0x80); e.runner(); e.prisoner(0x35)
    e.at(0xC0); e.repeat(0x60, 0x400, 12, 1, e.soldier)
    e.at(0x140); e.climber()
    e.at(0x1C0); e.prisoner(0x06); e.camp()
    e.at(0x280); e.drones()
    e.end()


def demo_marina(e):
    e.at(0x10); e.townsfolk(0x130); e.crate(0x18)
    e.at(0x40); e.runner()
    e.at(0x80); e.repeat(0x60, 0x400, 12, 1, e.soldier)
    e.at(0xC0); e.prisoner(0x35)
    e.at(0x140); e.climber(); e.camp()
    e.at(0x200); e.prisoner(0x06); e.drones()
    e.end()


def way_out(e, last=True):
    """The end of a part without a boss of its own. The actor 0548 says MISSION COMPLETE too; 03FC only closes the part (see build.py)."""
    e.cleared(); e.pause(0x40)
    e.spawn(0x0008, 0x0548 if last else 0x03FC, 0x100, 0x120)
    e.end()


def marina(e):
    e.at(0x10); e.townsfolk(0x130); e.crate(0x18)
    e.at(0x50); e.repeat(0x20, 0x130, 7, 3, e.soldier)
    e.at(0x100); e.prisoner(HEAVY); e.runner()
    e.at(0x150); e.jet(); e.soldier(-1)
    e.at(0x200); e.repeat(0x20, 0x2D0, 8, 3, e.swordsman); e.climber()
    e.at(0x270); e.climber(0x130, 0xB8); e.rocket()
    e.hold(0x280); e.jeep(); e.repeat(0x1C, 0x290, 10, 4, e.soldier); e.pause(0xC0); e.grenadier(0x130); e.grenadier(0x24, 0x120); e.pause(0x90); e.cleared(); e.go()
    e.at(0x3A0); e.crate(0x1C); e.prisoner(0x06)
    e.at(0x440); e.shield(); e.shield(); e.shield(-1)
    e.at(0x500); e.prisoner(FLAME, 0x88); e.climber()
    e.at(0x540); e.repeat(0x20, 0x640, 9, 3, e.soldier); e.drone()
    e.at(0x620); e.climber(); e.climber(0x160, 0xB0)
    e.at(0x680); e.dog(); e.dog(-1); e.drone(); e.crate(0x1C)
    e.hold(0x760); e.tank(); e.repeat(0x20, 0x770, 8, 3, e.swordsman); e.pause(0x100); e.tank(-1); e.pause(0x90); e.cleared(); e.go()
    e.at(0x7E0); e.slug(); e.prisoner(HEAVY)
    e.at(0x860); e.brown_tank(); e.repeat(0x20, 0x960, 9, 3, e.soldier)
    e.at(0x920); e.rocket(); e.rocket(-1); e.grenadier()
    e.at(0x9A0); e.prisoner(0x06)
    e.at(0xA00); e.tank(); e.repeat(0x20, 0xB00, 8, 3, e.soldier)
    e.at(0xAC0); e.climber(); e.climber(0x130, 0xB0); e.prisoner(LASER, 0x88)
    e.hold(0xC00); e.drones(); e.pause(0x60); e.repeat(0x20, 0xC10, 6, 3, e.swordsman); e.pause(0x80); e.cleared(); e.go()
    e.at(0xC80); e.crate(0x1C); e.crate(0x18, 0x60, RIGHT + 0x20); e.prisoner(ROCKETS)
    e.hold(0xDC0); e.cleared(); e.go(); e.pause(0x40)
    e.boss(KRAKEN)


def jlt(e):
    e.at(0x10); e.crate(0x1C); e.repeat(0x20, 0xE0, 6, 3, e.swordsman)
    e.at(0xC0); e.prisoner(HEAVY)
    e.at(0x140); e.repeat(0x20, 0x220, 8, 3, e.soldier); e.drone()
    e.at(0x200); e.climber(); e.rocket()
    e.at(0x280); e.prisoner(0x06); e.townsfolk()
    e.hold(0x300); e.jet(); e.pause(0x30); e.drone(); e.repeat(0x20, 0x310, 8, 4, e.soldier); e.pause(0x120); e.cleared(); e.go()
    e.at(0x3C0); e.climber(); e.climber(0x120, 0xB0); e.prisoner(FLAME, 0x88)
    e.at(0x440); e.shield(); e.shield(-1); e.rocket()
    e.at(0x500); e.repeat(0x1C, 0x600, 10, 4, e.swordsman); e.crate(0x1C)
    e.at(0x580); e.camp(); e.climber()
    e.at(0x620); e.walker_suit(); e.prisoner(ROCKETS)
    e.at(0x680); e.jeep(); e.soldier(-1); e.soldier(-1)
    e.hold(0x758); e.tank(); e.repeat(0x20, 0x768, 10, 4, e.soldier); e.pause(0x120); e.drone(); e.pause(0x90); e.cleared(); e.go()
    e.at(0x7C0); e.dog(); e.dog(-1); e.crate(0x1C); e.prisoner(0x06)
    e.at(0x860); e.jet(); e.repeat(0x20, 0x960, 8, 3, e.soldier)
    e.at(0x900); e.climber(); e.climber(0x130, 0xB0); e.shield()
    e.at(0x9A0); e.prisoner(HEAVY); e.rocket(); e.rocket(-1)
    e.at(0xA20); e.brown_tank(); e.repeat(0x20, 0xB20, 8, 3, e.swordsman)
    e.at(0xB00); e.prisoner(0x06)
    e.hold(0xBC0); e.drones(); e.repeat(0x20, 0xBD0, 6, 3, e.soldier); e.pause(0xC0); e.cleared(); e.go()
    e.at(0xC80); e.crate(0x1C); e.crate(0x18, 0x60, RIGHT + 0x20); e.prisoner(SHOTGUN)
    e.hold(0xDC0); e.cleared(); e.go(); e.pause(0x40)
    e.boss(SERPENT)


def desert(e):
    e.at(0x10); e.ridden_camel(); e.crate(0x18)
    e.at(0x80); e.repeat(0x28, 0x1A0, 7, 3, e.swordsman); e.riders(0x1A0, 3)
    e.at(0x140); e.prisoner(HEAVY)
    e.at(0x200); e.repeat(0x20, 0x300, 8, 3, e.soldier); e.grenadier(0x80)
    e.at(0x250); e.chief()
    e.at(0x2A0); e.jeep(); e.prisoner(0x06)
    e.hold(0x360); e.camel(); e.pause(0x60); e.caravan(); e.pause(0x90); e.camel(); e.repeat(0x1C, 0x370, 8, 4, e.swordsman); e.pause(0x120); e.cleared(); e.go()
    e.at(0x3E0); e.crate(0x1C)
    e.at(0x440); e.cannon(); e.climber()
    e.at(0x4C0); e.prisoner(ROCKETS, 0x90); e.riders(0x5C0, 3); e.repeat(0x20, 0x5C0, 8, 3, e.soldier)
    e.at(0x560); e.rocket(); e.climber(0x130, 0xB0); e.climber(0x100, 0xB0)
    e.at(0x600); e.slug(); e.prisoner(LASER)
    e.at(0x660); e.tank(); e.grenadier(0x140); e.grenadier(0x118, 0x120)
    e.hold(0x7A0); e.tank(); e.repeat(0x20, 0x7B0, 10, 4, e.soldier); e.pause(0x140); e.jeep(); e.pause(0x90); e.cleared(); e.go()
    e.at(0x7A0); e.dog(); e.camp(); e.crate(0x1C)
    e.at(0x820); e.repeat(0x20, 0x920, 9, 3, e.swordsman); e.riders(0x920, 3)
    e.at(0x880); e.chief()
    e.at(0x8C0); e.prisoner(0x06); e.shield(); e.shield(-1)
    e.at(0x960); e.brown_tank(); e.rocket(-1)
    e.at(0xA00); e.riders(0xB00, 3); e.repeat(0x20, 0xB00, 8, 3, e.soldier)
    e.at(0xA80); e.climber(); e.climber(0x120, 0xB8); e.climber(0x160, 0xB8); e.prisoner(HEAVY)
    e.hold(0xB80); e.fortress(); e.repeat(0x28, 0xB90, 5, 2, e.soldier); e.pause(0x100); e.cleared(); e.go()
    e.at(0xC40); e.crate(0x1C); e.crate(0x18, 0x60, RIGHT + 0x20); e.prisoner(0x06)
    e.hold(0xDC0); e.cleared(); e.go(); e.pause(0x40)
    e.boss(SCORPION)


def alquoz(e):
    e.at(0x10); e.crate(0x1C); e.repeat(0x20, 0x100, 8, 4, e.soldier)
    e.at(0xD0); e.prisoner(SHOTGUN); e.rocket()
    e.fight(0x170, e.soldier, 6, lambda: e.soldier(-1), e.jeep)
    e.fight(0x240, e.swordsman, 7, e.climber, lambda: e.climber(0x120, 0xB8))
    e.at(0x2C0); e.prisoner(HEAVY)
    e.hold(0x340); e.tank(); e.repeat(0x1C, 0x350, 10, 4, e.soldier); e.pause(0x100); e.tank(-1); e.pause(0x60); e.cleared(); e.go()
    e.at(0x380); e.miners(0x3F0, 3, 0x29)                     # the yards with the cranes
    e.at(0x3C0); e.crate(0x1C); e.prisoner(0x06)
    e.at(0x440); e.cannon()
    e.at(0x478); e.miners(0x498, 2)
    e.fight(0x4A0, e.soldier, 7, e.grenadier, lambda: e.grenadier(0xB0, 0x120))
    e.at(0x500); e.jet()
    e.fight(0x590, e.soldier, 8, e.dog, lambda: e.soldier(-1))
    e.at(0x5C0); e.climber(); e.shield(); e.shield(-1)
    e.at(0x640); e.miners(0x690, 3, 0x2A)                     # and the foundry
    e.at(0x660); e.townsfolk(); e.runner(); e.prisoner(FLAME)
    e.fight(0x6C0, e.swordsman, 9, e.drone, lambda: e.rocket(-1))
    e.hold(0x880); e.fortress(); e.repeat(0x28, 0x890, 6, 2, e.soldier); e.pause(0x100); e.cleared(); e.go()
    e.at(0x8A0); e.slug(); e.crate(0x1C); e.prisoner(0x06)
    e.at(0x910); e.brown_tank()
    e.fight(0x960, e.soldier, 7, e.rocket, e.climber)
    e.at(0x9E0); e.climber(); e.rocket(-1)
    e.fight(0xA88, e.swordsman, 7, e.tank)
    e.at(0xA98); e.prisoner(LASER)
    e.fight(0xB60, e.soldier, 7, e.dog, lambda: e.dog(-1), lambda: e.drones(3))
    e.at(0xB70); e.crate(0x1C)
    e.at(0xC40); e.prisoner(ROCKETS); e.crate(0x18)
    e.hold(0xDC0); e.tank(); e.repeat(0x20, 0xDD0, 6, 3, e.soldier); e.pause(0x100); e.cleared(); e.go(); e.crate(0x1C); e.prisoner(0x06); e.pause(0x80)
    e.prisoner(0x06); e.pause(0x60)                          # the fights are now spread along the way, no longer all in this square
    e.boss(GIANT)                                           # and the biggest one last


def jumeirah(e):
    e.at(0x10); e.townsfolk(0x130); e.crate(0x1C)
    e.at(0x60); e.repeat(0x20, 0x160, 9, 4, e.soldier); e.climber()
    e.at(0x120); e.prisoner(HEAVY); e.climber(0x130, 0xB0)
    e.fight(0x1C8, e.soldier, 10, e.jeep, lambda: e.rocket(-1), lambda: e.soldier(-1))
    e.at(0x260); e.repeat(0x1C, 0x340, 10, 4, e.swordsman); e.prisoner(0x06, 0x90)
    e.hold(0x380); e.drone(); e.repeat(0x20, 0x390, 13, 4, e.soldier); e.pause(0x120); e.drone(-1); e.pause(0x80); e.cleared(); e.go()
    e.at(0x420); e.climber(); e.climber(0x120, 0xB0); e.crate(0x1C)
    e.at(0x4C0); e.shield(); e.rocket()
    e.at(0x560); e.dog(); e.dog(-1); e.prisoner(FLAME); e.runner(); e.townsfolk()
    e.fight(0x5D0, e.swordsman, 13, e.tank, e.jet, lambda: e.dog(-1))
    e.at(0x740); e.climber(); e.climber(0x130, 0xB0)
    e.at(0x780); e.slug(); e.prisoner(SHOTGUN)
    e.hold(0x860); e.tank(); e.grenadier(); e.grenadier(0xB0, 0x120); e.pause(0x80); e.repeat(0x20, 0x870, 11, 3, e.soldier); e.tank(-1); e.pause(0x100); e.cleared(); e.go()
    e.at(0x900); e.jet(); e.drone(); e.crate(0x1C)
    e.at(0x9C0); e.brown_tank(); e.repeat(0x20, 0xAC0, 9, 4, e.soldier)
    e.at(0xA60); e.climber(); e.climber(0x120, 0xB0); e.rocket(); e.prisoner(0x06)
    e.at(0xB20); e.cannon(); e.rocket(-1)
    e.at(0xC00); e.prisoner(HEAVY); e.crate(0x1C); e.crate(0x18, 0x60, RIGHT + 0x20)
    e.hold(0xDC0); e.cleared(); e.drones(); e.pause(0xC0); e.cleared()
    e.crate(0x1C); e.prisoner(LASER); e.pause(0x80)
    e.boss(RACER, False)                                     # the golden car


def burj(e):
    e.at(0x10); e.crate(0x1C); e.repeat(0x20, 0x100, 9, 4, e.soldier)
    e.at(0xC0); e.drone(); e.prisoner(HEAVY)
    e.fight(0x178, e.swordsman, 13, e.rocket, lambda: e.soldier(-1), e.dog)
    e.at(0x220); e.climber(); e.tank()
    e.at(0x2A0); e.prisoner(0x06)
    e.hold(0x340); e.rocket(); e.rocket(-1); e.repeat(0x1C, 0x350, 15, 4, e.soldier); e.pause(0x100); e.tank(); e.pause(0x90); e.cleared(); e.go()
    e.at(0x3C0); e.crate(0x1C); e.climber(); e.climber(0x120, 0xB0)
    e.fight(0x4A0, e.soldier, 14, lambda: e.rocket(-1), e.jet, e.shield)
    e.at(0x520); e.prisoner(LASER); e.drone()
    e.at(0x5C0); e.walker_suit(); e.climber()
    e.hold(0x6C0); e.fortress(); e.repeat(0x28, 0x6D0, 9, 2, e.soldier); e.pause(0x100); e.cleared(); e.go()
    e.at(0x700); e.dog(); e.dog(-1); e.prisoner(SHOTGUN); e.climber(); e.climber(0x130, 0xB0); e.crate(0x1C)
    e.at(0x7C0); e.repeat(0x1C, 0x8A0, 10, 4, e.swordsman); e.rocket()
    e.at(0x860); e.prisoner(0x06)
    e.hold(0x8C0); e.tank(); e.repeat(0x1C, 0x8D0, 15, 4, e.soldier); e.pause(0x100); e.rocket(); e.fortress(); e.pause(0x140)
    way_out(e, False)


def helipad(e):
    """The roof of the sail: only the genie."""
    e.at(1); e.crate(0x1C); e.prisoner(0x35, x=0x120)
    e.at(0x60); e.crate(0x18)
    e.boss(GENIE)


# ---- the first parts of Missions 2 to 5: no boss, the way goes on to the map that has one ----
def beach(e):
    e.at(0x10); e.townsfolk(0x130); e.crate(0x1C)
    e.at(0x50); e.repeat(0x24, 0x120, 6, 3, e.old_soldier); e.runner()
    e.at(0xE0); e.prisoner(HEAVY); e.climber()
    e.at(0x140); e.ridden_camel(); e.repeat(0x20, 0x220, 7, 3, e.swordsman)
    e.at(0x1E0); e.jet(); e.climber(0x130, 0xB0)
    e.hold(0x2F0); e.repeat(0x1C, 0x300, 10, 4, e.soldier); e.rocket(); e.pause(0x90); e.drones(3); e.pause(0x90); e.cleared(); e.go()
    e.at(0x340); e.crate(0x18); e.prisoner(0x06)
    e.at(0x3A0); e.shield(); e.shield(-1); e.dog()
    e.hold(0x450); e.climber(0x120, 0xD0); e.climber(0x100, 0xD0); e.repeat(0x20, 0x460, 9, 4, e.soldier); e.pause(0xA0); e.jet(); e.climber(0xD0, 0xD0); e.pause(0x60); e.shield(-1); e.pause(0x80); e.cleared(); e.go()
    e.at(0x4A0); e.prisoner(SHOTGUN, 0x90); e.camel(); e.chief()
    e.at(0x520); e.repeat(0x20, 0x5A0, 6, 3, e.swordsman); e.grenadier(); e.grenadier(0xB0, 0x120)
    e.hold(0x5D0); e.tank(); e.repeat(0x20, 0x5E0, 10, 4, e.soldier); e.pause(0xC0); e.camp(0x100); e.rocket(-1); e.pause(0xA0); e.cleared(); e.go()
    e.at(0x640); e.crate(0x1C); e.prisoner(ROCKETS)
    e.at(0x6A0); e.dog(); e.dog(-1); e.jet(); e.repeat(0x20, 0x760, 7, 3, e.soldier)
    e.at(0x740); e.jeep(); e.climber()
    e.at(0x7E0); e.prisoner(0x06); e.crate(0x18)
    e.hold(0x8C0); e.drones(); e.repeat(0x1C, 0x8D0, 12, 4, e.swordsman); e.pause(0x100); e.brown_tank(); e.pause(0x60); e.repeat(0x20, 0x8D0, 6, 3, e.soldier); e.pause(0xC0); e.cleared()
    e.crate(0x1C); e.dog(); e.dog(-1); e.pause(0x60); e.tank(); e.repeat(0x20, 0x8D0, 8, 3, e.soldier); e.pause(0x100)
    way_out(e, False)


def metro(e):
    e.at(0x10); e.runner(); e.crate(0x1C)
    e.at(0x50); e.repeat(0x20, 0x130, 7, 3, e.swordsman)
    e.at(0x100); e.prisoner(HEAVY); e.climber()
    e.at(0x180); e.shield(); e.shield(-1); e.repeat(0x20, 0x240, 6, 3, e.soldier)
    e.hold(0x2A0); e.climber(0xE0, 0xC0); e.climber(0x120, 0xC0); e.repeat(0x1C, 0x2B0, 9, 4, e.swordsman); e.pause(0xC0); e.jet(); e.jet(-1); e.pause(0x80); e.cleared(); e.go()
    e.at(0x320); e.crate(0x18); e.prisoner(SHOTGUN, 0x90)
    e.at(0x3A0); e.dog(); e.dog(); e.dog(-1)
    e.at(0x420); e.repeat(0x20, 0x500, 8, 3, e.soldier); e.rocket(); e.climber(0x130, 0xB0)
    e.at(0x4C0); e.prisoner(0x06); e.townsfolk()
    e.hold(0x510); e.drone(); e.drone(-1); e.repeat(0x20, 0x520, 9, 4, e.soldier); e.pause(0x100); e.rocket(); e.rocket(-1); e.pause(0x80); e.cleared(); e.go()
    e.at(0x5E0); e.crate(0x1C); e.repeat(0x20, 0x6C0, 7, 3, e.swordsman)
    e.at(0x680); e.climber(); e.climber(0x120, 0xB0); e.prisoner(LASER)
    e.at(0x740); e.tank(); e.shield()
    e.at(0x7E0); e.crate(0x18); e.prisoner(0x06)
    e.hold(0x8C0); e.jeep(); e.repeat(0x1C, 0x8D0, 10, 4, e.soldier); e.pause(0xE0); e.drones(); e.pause(0x90)
    way_out(e, False)


def ruins(e):
    e.at(0x10); e.crate(0x1C); e.repeat(0x28, 0x120, 6, 3, e.swordsman)
    e.at(0xC0); e.riders(0x1A0, 3); e.prisoner(HEAVY)
    e.at(0x160); e.climber(0x130, 0xD0); e.climber(0x150, 0xD0); e.rocket()
    e.at(0x1B0); e.chief()
    e.at(0x1E0); e.repeat(0x20, 0x2A0, 7, 3, e.soldier); e.grenadier(0x80)
    e.hold(0x360); e.caravan(); e.pause(0x60); e.camel(); e.repeat(0x1C, 0x370, 8, 4, e.swordsman); e.pause(0x90); e.camel(); e.drone(); e.pause(0xA0); e.cleared(); e.go()
    e.at(0x3A0); e.prisoner(0x06); e.crate(0x18)
    e.at(0x3F0); e.slug(); e.camp()
    e.at(0x440); e.tank(); e.repeat(0x20, 0x500, 7, 3, e.soldier)
    e.at(0x4C0); e.riders(0x540, 2); e.climber(); e.shield(-1); e.prisoner(FLAME)
    e.fight(0x570, e.swordsman, 7, e.camel, e.camel, lambda: e.rocket(-1), e.jeep)
    e.at(0x600); e.repeat(0x20, 0x6C0, 7, 3, e.swordsman); e.climber(0x130, 0xC0); e.prisoner(SHOTGUN)
    e.at(0x640); e.chief()
    e.at(0x6A0); e.crate(0x1C); e.riders(0x760, 3)
    e.hold(0x7C0); e.brown_tank(); e.repeat(0x20, 0x7D0, 9, 4, e.soldier); e.pause(0x100); e.camel(); e.camel(); e.pause(0x90)
    way_out(e, False)


def factory(e):
    """More machines than men here, but the old rebels guard the gate and the control room."""
    e.at(0x10); e.crate(0x1C); e.repeat(0x20, 0x100, 7, 3, e.old_soldier)
    e.at(0xC0); e.climber(0x130, 0xC8); e.prisoner(HEAVY)
    e.fight(0x130, e.swordsman, 6, e.dog, lambda: e.soldier(-1))
    e.at(0x1E0); e.drone(); e.rocket(); e.prisoner(0x06)
    e.hold(0x220); e.repeat(0x1C, 0x230, 10, 4, lambda: e.one_of(e.old_soldier, lambda: e.new(RIFLE))); e.pause(0x90); e.dog(); e.dog(-1); e.pause(0x60); e.jet(); e.pause(0x90); e.cleared(); e.go()
    e.at(0x320); e.crate(0x18); e.shield(); e.shield()
    e.at(0x3A0); e.prisoner(SHOTGUN, 0xB0); e.climber(0x120, 0xD0); e.climber(0x150, 0xD0)
    e.fight(0x410, e.soldier, 8, lambda: e.dog(-1), e.jeep)
    e.at(0x4C0); e.rocket(-1); e.prisoner(LASER)
    e.hold(0x590); e.tank(); e.repeat(0x1C, 0x5A0, 10, 4, lambda: e.one_of(e.old_swordsman, lambda: e.new(BLADE))); e.pause(0xE0); e.drones(); e.pause(0x90); e.cleared(); e.go()
    e.at(0x600); e.crate(0x1C); e.prisoner(0x06)
    e.at(0x660); e.dog(); e.jet(); e.repeat(0x20, 0x740, 8, 3, e.soldier)
    e.fight(0x710, e.soldier, 7, e.climber, lambda: e.shield(-1), e.grenadier)
    e.at(0x7A0); e.brown_tank(); e.prisoner(HEAVY)
    e.fight(0x860, e.swordsman, 8, lambda: e.climber(0x130, 0xB8), e.dog)
    e.at(0x870); e.crate(0x18)
    e.at(0x920); e.prisoner(0x06); e.crate(0x1C)
    e.hold(0x9C0); e.tank(); e.repeat(0x1C, 0x9D0, 12, 4, e.soldier); e.pause(0x100); e.fortress(); e.pause(0xC0)
    way_out(e, False)


def build(rom, name, index):
    e = Script(rom, index)
    if QUICK and name in ("alquoz", "jumeirah", "burj", "beach", "metro", "ruins", "factory"):
        e.at(1)
        e.boss(GIANT) if name == "alquoz" else e.boss(RACER, False) if name == "jumeirah" else way_out(e, False)
    else:
        globals()[name](e)
    return bytes(e.out) + bytes(len(e.out) % 2)
