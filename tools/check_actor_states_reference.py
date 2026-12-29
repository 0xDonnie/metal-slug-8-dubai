#!/usr/bin/env python3
"""Compare whole actor frames with silent MAME: every state of a family, started from captured work RAM.

Each chain takes one captured 64 KiB work RAM image and one actor in it, enters a state (optionally with seeded random
changes to the actor's fields) and runs the native handler for some frames, feeding every frame's actor and RNG back
into the captured image. MAME then runs the same handler on the same input image for every frame on its own, so one
difference cannot hide or cause another. Compared: all work RAM except the runner's stack page and the terrain scratch
that is dead between calls, the words written to video memory, and the A6 the dispatcher resumes from.

  python tools/check_actor_states_reference.py --family rebel --image <ram.bin>:<actor hex> ...
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from contextlib import redirect_stdout
import io
from pathlib import Path
import collections
import random
import struct
import subprocess
import tempfile

from audit_recomp import ROOT, audit, audit_mame_archive
from check_terrain_entry import DEAD_SCRATCH
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS
from reference_environment import clean_reference_environment

RNG = slice(0x0016, 0x0088)       # table 0x100016 and cursor 0x100084
CLOCK, PARITY = 0x5B0A, 0x000F    # motion stamp clock and blink parity
CREDITS = "0305"                   # the MVS credit bytes 0xD00034 and 0xD00035 both sides read
OBJECT_BYTES = 0xA8
LADDERS, GRID = (0xC26C, 0xC2BE), 0xC538 + 0x86
# 0x10C33C is the stack pointer the script interpreter saved, which depends on the stack the frame was entered with.
IGNORED = {address - 0x100000 for address in DEAD_SCRATCH} | set(range(0xF100, 0xF300)) | set(range(0xC33C, 0xC340))

# Set-up states of the rebel (P1 0x08CF58..0x08E565); their frame states follow by themselves.
REBEL = [0x8CF58, 0x8CFA0, 0x8CFE6, 0x8D800, 0x8D40A, 0x8D450, 0x8D4AC, 0x8D5F0, 0x8D638, 0x8D6D6, 0x8D752, 0x8D7BC,
         0x8D91C, 0x8DA0C, 0x8DA72, 0x8DAC6, 0x8DB8E, 0x8DBFA, 0x8DC46, 0x8DC8E, 0x8DCD0,
         0x8DD3A, 0x8DE48, 0x8DD7C, 0x8DE8A, 0x8DDE2, 0x8DEEC,
         0x8E1F2, 0x8E20E, 0x8E21A, 0x8E226, 0x8E232, 0x8E324, 0x8E338, 0x8E372, 0x8E412, 0x8E480, 0x8CE16]


def queued_garbage(ram):
    """The registers P1 0x001428 saves for the queued drawing 0x096C62, which reads only D0-D5, A0 and A1."""
    top, unread = struct.unpack_from(">I", ram, 0x1092)[0] - 0x100000, set()
    for entry in range(0x1052, max(top, 0x0092) - 1, -0x40):
        if struct.unpack_from(">I", ram, entry + 0x3C)[0] == 0x96C62:
            unread |= set(range(entry + 0x18, entry + 0x20)) | set(range(entry + 0x28, entry + 0x38))
    return unread


def change_rebel(rng, ram, base):
    """Random but plausible rebel fields: ground/wall flags, speeds, wanted X, feature bits, timers and the crowd."""
    word = lambda offset, value: struct.pack_into(">H", ram, base + offset, value & 0xFFFF)
    long = lambda offset, value: struct.pack_into(">I", ram, base + offset, value & 0xFFFFFFFF)
    x = struct.unpack_from(">H", ram, base + 0x3C)[0]
    ram[base + 0x13] = (ram[base + 0x13] & 0xBE) | rng.choice((0x40, 0x40, 0x40, 0)) | rng.getrandbits(1)
    ram[base + 0x14] = (ram[base + 0x14] & 0x7E) | (rng.random() < 0.3)
    ram[base + 0x7A] = rng.getrandbits(8) if rng.random() < 0.6 else ram[base + 0x7A]
    long(0x30, rng.randint(-0x40000, 0x40000)); long(0x34, rng.randint(-0x60000, 0x80000))
    long(0x60, rng.randint(-0x48000, 0x48000))
    long(0x82, ((x + rng.choice((rng.randint(-20, 20), rng.randint(-160, 160)))) << 16) | rng.getrandbits(16))
    long(0x86, rng.choice((rng.randint(-0x80, 0x80), rng.randint(-0x60000, 0x60000)))); word(0x8A, rng.getrandbits(16))
    word(0x90, rng.choice((0, 0x20, 0x100))); word(0x8C, x + rng.randint(-80, 80)); word(0x80, rng.randint(0, 6))
    word(0x6E, rng.choice((0, 0, 40, 0xFFFF))); word(0x72, rng.choice((0, 90, 90, 90)))
    word(0x74, rng.randint(0, 7)); word(0x76, rng.getrandbits(1))
    ram[base + 0x7F] = rng.choice((2, 0x10, 0x12, 0xE0, 4, 8, 0xFF)); ram[base + 0x7C] = rng.randint(0, 3)
    if rng.random() < 0.7:   # a ladder with that id near the actor, in both frame buffers
        local_x, local_y = (struct.unpack_from(">H", ram, base + offset)[0] for offset in (0x28, 0x2C))
        for table in LADDERS:
            struct.pack_into(">HHHHBB", ram, table, (local_x + rng.randint(-6, 6)) & 0xFFFF, 0,
                             (local_y - rng.randint(0, 96)) & 0xFFFF, 0, 96, ram[base + 0x7C])
            struct.pack_into(">H", ram, table + 0x50, 10)
    if rng.random() < 0.3:   # scatter thin platforms / walls (cell shape 0x3C) over the terrain grid
        share = rng.choice((0.2, 0.5, 0.95))
        for cell in range(GRID, GRID + 0x1000):
            if rng.random() < share:
                ram[cell] = rng.choice((0x0F, 0x0F, 0x1F))


def change_name_entry(rng, ram, base):
    """Random name, letter, timers, pad edges and score table for the high-score name entry and the player HUD."""
    table, letters = 0xF00A, b" ABCDEFGHIJKLMNOPQRSTUVWXYZ.?!&\x7f"
    scores = sorted((rng.randint(0, 6) * 0x100 for _ in range(10)), reverse=True)
    for row, score in enumerate(scores):
        struct.pack_into(">I3sBBB", ram, table + 10 * row, score, bytes(rng.choices(letters[1:27], k=3)), rng.randint(0, 3), row, 0)
    for offset in range(0xF000, 0xF00A):
        if offset != 0xF003:
            ram[offset] = rng.getrandbits(8)
    for record in (0xE86E, 0xE878):
        name = bytes(rng.choices(letters[:-1], k=3)) if rng.random() < 0.7 else rng.choice(
            (b"SEX", b"SM ", b"S M", b" SM", b"   ", b"AAA", b"ASS"))
        struct.pack_into(">I3sBBB", ram, record, rng.randint(1, 7) * 0x100 - rng.choice((0, 0, 1)), name, rng.randint(0, 3), 0, 0)
    ram[0xE86C], ram[0xE86D] = rng.choice((0, 0xFF)), rng.choice((0, 0xFF))
    ram[0xC313] = 0xFF
    handler = struct.unpack_from(">I", ram, base)[0]
    if handler >> 12 != 0xCC:
        return
    word = lambda offset, value: struct.pack_into(">H", ram, base + offset, value & 0xFFFF)
    slot, place = rng.getrandbits(1), rng.randint(0, 3)
    record = 0xE878 if slot else 0xE86E
    word(0x6C, slot); word(0x6E, 0x7303 if slot else 0x7083); struct.pack_into(">I", ram, base + 0x70, 0x100000 + record + 4)
    word(0x74, rng.randint(0, 9)); word(0x76, place)
    word(0x78, letters.index(ram[record + 4 + min(place, 2)]) if rng.random() < 0.8 else 0x1F)
    word(0x7A, rng.randint(1, 15)); word(0x7C, rng.choice((1, 0, 0x25, rng.randint(1, 60))))
    word(0x7E, rng.choice((1, 600, 300))); word(0x80, rng.choice((1, 300, 100)))
    ram[base + 0x82] = rng.choice((0, 0, 0xFF))


def press_pads(rng, ram):
    for pad in (0x651C, 0x6522):
        ram[pad + 3] = rng.choice((0, 0, 0x10, 0x10, 0x20))
        ram[pad + 4] = ram[pad + 3] | rng.choice((0, 0, 4, 8))


# The breakable prop of P1 0x0657C4..0x06597B (kinds 0..2) and the pieces it throws (0x0659F2, kinds 0..5).
PROP = [0x657C4, 0x659F2, 0x65A46]


def change_prop(rng, ram, base):
    handler = struct.unpack_from(">I", ram, base)[0]
    word = lambda offset, value: struct.pack_into(">H", ram, base + offset, value & 0xFFFF)
    long = lambda offset, value: struct.pack_into(">I", ram, base + offset, value & 0xFFFFFFFF)
    word(0x6C, rng.randint(0, 2 if handler < 0x659F2 else 5))
    ram[base + 0x14] = (ram[base + 0x14] & 0x7F) | rng.choice((0, 0x80))
    ram[base + 0x13] = (ram[base + 0x13] & 0xBE) | rng.choice((0x40, 0)) | rng.getrandbits(1)
    if handler >= 0x659F2:
        long(0x20, 0xBA78A + 0x140 * rng.randint(0, 3)); word(0x24, 0); word(0x26, 0x100)
        ram[base + 0x68] = rng.choice((ram[base + 0x68], 0xFF))
        long(0x30, rng.randint(-0x20000, 0x20000)); long(0x34, rng.randint(-0x60000, 0x40000)); word(0x7C, rng.randint(1, 60))


# Mission 1 states that only play off the recorded path reaches (src/recomp/mission1_actors.inc) and the states around
# them. Every change also covers the shared parts: ground and facing flags, a kill by a random hit class, the player's X.
PLAYER = 0x1494


def change_mission1(rng, ram, base):
    word = lambda offset, value: struct.pack_into(">H", ram, base + offset, value & 0xFFFF)
    long = lambda offset, value: struct.pack_into(">I", ram, base + offset, value & 0xFFFFFFFF)
    get = lambda offset: struct.unpack_from(">H", ram, base + offset)[0]
    handler = struct.unpack_from(">I", ram, base)[0]
    ram[base + 0x13] = (ram[base + 0x13] & 0xBE) | rng.choice((0x40, 0x40, 0)) | rng.getrandbits(1)
    if rng.random() < 0.6:   # someone close by, facing either way
        struct.pack_into(">H", ram, PLAYER + 0x3C, (get(0x3C) + rng.choice((rng.randint(-40, 40), rng.randint(-160, 160)))) & 0xFFFF)
        ram[PLAYER + 0x13] ^= rng.getrandbits(1)
    if 0xAE3A <= handler <= 0xBB0D:       # hiding rebel and its bundle
        word(0x7C, rng.choice((0, 0, struct.unpack_from(">H", ram, 0xE7A0)[0] + rng.randint(-1, 1))))
        word(0x84, rng.randint(0, 0x400)); word(0x86, rng.randint(0, 9))
        ram[base + 0x5E] = rng.getrandbits(8)
    elif 0x48400 <= handler <= 0x48A00:   # grenadier
        long(0x34, rng.randint(-0x60000, 0x80000))
        if rng.random() < 0.2:
            ram[(struct.unpack_from(">I", ram, base + 0x74)[0] - 0x100000 & 0xFFFF) + 0x14] |= 0x80
        return
    elif 0x8C310 <= handler <= 0x8C5E6:   # charging rebel
        ram[base + 0x7A] = rng.choice((0, 0, 0xFF)); long(0x60, rng.randint(-0x30000, 0x30000))
        word(0x6E, rng.choice((0, 0, 3))); word(0x72, rng.randint(0, 2)); word(0x70, rng.randint(1, 60))
    elif 0xAC8F0 <= handler <= 0xAD100:   # centipede segment
        long(0x30, rng.randint(-0x40000, 0x40000)); long(0x34, rng.randint(-0x100000, 0x60000)); ram[base + 0x5E] = rng.choice((0, 0xFF))
        ram[base + 0x94] = rng.randint(0, 9); word(0x8A, rng.choice((0x1F, 1, 0x101, 0x100))); word(0x8C, rng.randint(1, 5)); word(0x92, 5)
        return
    elif 0x6AD00 <= handler <= 0x6BC48:   # SV-001
        if handler >= 0x6B282:
            for offset in (0x81, 0x86, 0x87, 0x88):
                ram[base + offset] = rng.choice((0, 0xFF))
            word(0x78, rng.randint(0, 0x20))
        long(0x60, rng.randint(-0x60000, 0x60000)); word(0x7C, rng.choice((0, 2)))
        if rng.random() < 0.5:            # the pads: Slug Attack, or jump and steer
            struct.pack_into(">HHHHHH", ram, 0xE7D6, *(rng.choice((0x80, 0x88, 0x28, 0x24, 0x08, 0x02, 0x40)) for _ in range(6)))
        return
    elif 0xA09D0 <= handler <= 0xA0AB6:   # boss turret: its rider destroyed
        if rng.random() < 0.6:
            ram[(struct.unpack_from(">I", ram, base + 0x6C)[0] - 0x100000 & 0xFFFF) + 0x14] |= 0x80
        return
    if rng.random() < 0.4:
        ram[base + 0x14] |= 0x80
        ram[base + 0x58] = rng.choice((1, 3, 5, 6, 7, 9, 10, 11, 11, 12, 13))


# Mission 2's own actors (src/recomp/mission2_actors.inc). They start from the image's state or --state: most need fields
# that their parent sets, so use an image with an actor of the same kind.
def change_mission2(rng, ram, base):
    word = lambda offset, value: struct.pack_into(">H", ram, base + offset, value & 0xFFFF)
    long = lambda offset, value: struct.pack_into(">I", ram, base + offset, value & 0xFFFFFFFF)
    get = lambda offset: struct.unpack_from(">H", ram, base + offset)[0]
    scroll = struct.unpack_from(">H", ram, 0xE7A0)[0]
    handler = struct.unpack_from(">I", ram, base)[0]
    kind = lambda first, last: first <= handler <= last

    def some(chance, change):
        if rng.random() < chance:
            change()

    def moves(speed=0x40000):
        long(0x30, rng.randint(-speed, speed)); long(0x34, rng.randint(-speed, speed))
        ram[base + 0x13] = (ram[base + 0x13] & 0x3F) | rng.choice((0x40, 0x40, 0, 0x80, 0xC0))

    def struck(chance=0.3):
        if rng.random() < chance:
            ram[base + 0x14] |= rng.choice((0x80, 0x80, 0))
            ram[base + 0x58] = rng.choice((1, 3, 5, 6, 7, 9, 10, 11, 12, 13, 0x10))
            word(0x4E, rng.choice((0, 0, get(0x4E), 1)))

    ram[CLOCK], ram[PARITY] = rng.getrandbits(8), rng.getrandbits(8)
    if rng.random() < 0.6:   # someone close by, facing either way
        for offset, reach in ((0x3C, 160), (0x40, 80)):
            near = (get(offset) + rng.choice((rng.randint(-16, 16), rng.randint(-reach, reach)))) & 0xFFFF
            struct.pack_into(">H", ram, PLAYER + offset, near)
        ram[PLAYER + 0x13] ^= rng.getrandbits(1)
    if kind(0x92DD8, 0x94A00):   # the player: 0x093122..0x0936FF as a mummy, else in any form
        ram[base + 0x91] = 3 if kind(0x93122, 0x936FF) else rng.choice((0, 1, 2, 2))
        ram[base + 0x92] = rng.choice((ram[base + 0x91], 0, 2, 3)); word(0x6C, rng.randint(0, 3))
        pad = rng.choice((0, 1, 2, 4, 8)) | rng.choice((0, 0, 0x10, 0x20, 0x20, 0x40, 0x80))
        for at in (0xE7D6, 0xE7DC):
            struct.pack_into(">HHH", ram, at, *(rng.choice((pad, pad & 0xF, 0)) for _ in range(3)))
        ram[base + 0x13] = (ram[base + 0x13] & 0x3E) | rng.choice((0x40, 0x40, 0)) | rng.getrandbits(1)
        some(0.5, lambda: (long(0x30, rng.randint(-0x40000, 0x40000)), long(0x34, rng.randint(-0x80000, 0x80000))))
        some(0.5, lambda: long(0x60, rng.randint(-0x20000, 0x20000)))
        ram[base + 0x96] = rng.choice((0, 0, 2)); ram[base + 0x90] = rng.choice((0, 0, 1)); ram[base + 0x98] ^= rng.choice((0, 0x20, 1))
        ram[base + 0x5E] = rng.choice((0, 0xFF)); word(0x7E, rng.randint(0, 3)); ram[base + 0x84] = rng.choice((0, 0x10, 0x20))
        struck(0.15)
        return
    if kind(0x9DBF0, 0x9EAD0):   # the Slugnoid and its rider: the pads, what it can still do and its armour
        presses = [rng.choice((0, 1, 2, 4, 8)) | rng.choice((0, 0, 0x10, 0x20, 0x20, 0x40, 0x80)) for _ in range(2)]
        struct.pack_into(">HHHHHH", ram, 0xE7D6, *(rng.choice((value, value & 0xF, 0)) for value in presses for _ in range(3)))
        some(0.7, moves)
        ram[base + 0x81] = presses[0]; ram[base + 0x82] = rng.randint(0, 0x10); ram[base + 0x86] = rng.choice((0, 0, 1, 3))
        ram[base + 0x87] = rng.randint(0, 10)
        for offset in (0x76, 0x77, 0x80, 0x8D):
            some(0.4, lambda: ram.__setitem__(base + offset, rng.choice((0, 0xFF))))
        ram[0xE882 + 0x1F] = rng.randint(0, 3); struct.pack_into(">H", ram, 0xE882 + 0x18, rng.choice((0, 8, 0x10, 0x20, 0x30)))
        struck()
        return
    struck(0.3)
    if kind(0x20958, 0x21576):     # the machine in the shaft
        word(0x72, rng.randint(1, 3)); ram[base + 0x7E] = ram[base + 0x7F] = rng.randint(1, 2)
        ram[base + 0x81] = rng.randint(0, 4); ram[base + 0x82] = rng.randint(0, 3); ram[base + 0x8D] = rng.getrandbits(8)
        word(0x4E, rng.choice((get(0x4E), 1, 1750, 1751, 0))); word(0x40, rng.randint(0x90, 0x180)); some(0.5, moves)
    elif kind(0x215E0, 0x217B6):   # its parts
        some(0.2, lambda: ram.__setitem__(base + 0x86, ram[base + 0x86] ^ 1)); ram[base + 0x8A] = rng.getrandbits(2)
    elif kind(0x217CE, 0x21CA0):   # its orbs
        word(0x60, rng.randint(0x100, 0x500)); ram[base + 0x83] = rng.getrandbits(8); word(0x72, rng.randint(1, 9))
        ram[base + 0x84] = (ram[base + 0x83] & 0xF8) + 8 * rng.randint(-3, 3) & 0xF8 | rng.getrandbits(1); ram[base + 0x8D] = rng.choice((0, 0x80))
        some(0.1, lambda: ram.__setitem__(0xC322, 1))
    elif kind(0x148CC, 0x14E04):   # civilians
        ram[base + 0x7A] = rng.randint(0, 3); ram[base + 0x7B] = rng.randint(0, 2)
        word(0x6E, scroll + rng.randint(-2, 2)); word(0x74, rng.randint(1, 3)); some(0.5, moves)
    elif kind(0xB5784, 0xB62F2):   # mummies
        word(0x6C, rng.randint(0, 2)); word(0x90, rng.randint(1, 4)); ram[base + 0x93] = rng.randint(0, 3)
        ram[base + 0x95] = rng.getrandbits(1); some(0.5, moves)
    elif kind(0x6CDE4, 0x6DB1E):   # bats
        some(0.6, moves); word(0x72, rng.randint(1, 4))
    elif kind(0x4900E, 0x492CE):   # the runner
        word(0x70, rng.randint(0, 3)); word(0x74, rng.randint(1, 40)); some(0.4, moves)
    elif kind(0x71DCA, 0x71F56) or kind(0x71F96, 0x72192):   # sand and rocks
        word(0x72, rng.randint(1, 3)); word(0x78, rng.randint(1, 3)); word(0x6E, scroll + rng.randint(-2, 2)); some(0.5, moves)
    elif kind(0x722D2, 0x7247A):   # the statue
        ram[0x5CD6] = rng.choice((0, 0xFF)); word(0x72, rng.randint(1, 3))
    elif kind(0x4D8E4, 0x4E11C) or kind(0x5DAFC, 0x5DC3E) or kind(0x763B8, 0x7658A) or kind(0x48172, 0x482B4):
        some(0.5, moves)


MISSION1 = {"hider": [0xB146, 0xB19A, 0xB2C2, 0xB2D6, 0xB3DA, 0xB9F0, 0xBA4A, 0xBA78, 0xBAA6, 0xBADE],
            "grenadier": [0x48730, 0x48762], "vault": [0x53FEC], "charger": [0x8C496, 0x8C534, 0x8C566, 0x8C5B0, 0x8C5E6],
            "segment": [0xAC154, 0xACDE2, 0xACDF2, 0xACF78, 0xACFBE],
            "tank": [0x6AEB2, 0x6AF54, 0x6B0A8, 0x6B190, 0x6B282, 0x6B2B2, 0x6B2E0, 0x6B358, 0x6B38E, 0x6B420, 0x6BC30],
            "turret": [0xA09D6, 0xA09EE, 0xA0A10, 0xA0A2A, 0xA0A5A, 0xA0A84, 0xA0AB6]}

# Name entry (P1 0x0CC210..0x0CC691) and the HUD states around it. +0x5E of the HUD actor ends its wait.
NAME_ENTRY = [0xCC210, 0xCC218, 0xCC27A, 0xCC432, 0xCC47C]
FAMILIES = {"rebel": (REBEL, change_rebel, None), "captured": ([None], lambda rng, ram, base: None, None),
            "mission2": ([None], change_mission2, None),
            "prop": (PROP, change_prop, None), "name": (NAME_ENTRY, change_name_entry, press_pads),
            **{name: (states, change_mission1, None) for name, states in MISSION1.items()}}


def display_writes(text):
    """The data words an actor sent to video memory, as (address, word), with the LSPC address and increment applied."""
    log, address, step = [], 0, 1
    for item in ([] if text == "-" else text.split(";")):
        register, value = (int(part, 16) for part in item.split(":"))
        if register == 0x3C0000:
            address = value
        elif register == 0x3C0004:
            step = value
        elif register == 0x3C0002:   # the MAME log holds no timer or mode registers
            log.append((address, value))
            address = (address + step) & 0xFFFF
    return b"".join(struct.pack(">HH", *entry) for entry in log)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--image", action="append", default=[], metavar="RAM:ACTOR",
                        help="captured 64 KiB work RAM and the actor address in it, hexadecimal")
    parser.add_argument("--images", type=Path, action="append", default=[], metavar="DIR",
                        help="every *_<actor>.ram image in it (display_probe playstates and playboth)")
    parser.add_argument("--second", action="store_true", help="run only the states' second translation, without falling back on the first")
    parser.add_argument("--callbacks", action="store_true",
                        help="run the animation callback or stage hook that starts each image's name: <address>_<A0>_..._<actor>.ram")
    parser.add_argument("--family", choices=sorted(FAMILIES), default="rebel",
                        help="'captured' runs the image's own handler without changes")
    parser.add_argument("--state", action="append", type=lambda v: int(v, 16), help="only these states, hexadecimal")
    parser.add_argument("--set", action="append", default=[], metavar="OFFSET=WORD", help="actor word to start from, hexadecimal")
    parser.add_argument("--seeds", type=int, default=4, help="chains per image and state; seed 0 keeps the captured fields")
    parser.add_argument("--frames", type=int, default=24)
    parser.add_argument("--jobs", type=int, default=6, help="MAME processes")
    parser.add_argument("--keep-going", action="store_true", help="list every differing state instead of the first few")
    parser.add_argument("--keep-declined", type=Path, metavar="DIR", help="copy the work RAM of every frame the native code declines")
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/recomp_probe.exe")
    args = parser.parse_args()
    p1, p2 = ROOT / "ROM/extracted/241-p1.be.bin", ROOT / "ROM/extracted/241-p2.be.bin"
    with redirect_stdout(io.StringIO()):  # one line per fingerprint; a mismatch still raises
        audit(p1)
    audit_mame_archive(args.rompath / "mslug2.zip")
    states, change, press = FAMILIES[args.family]
    states = args.state or states
    args.image += [f"{path}:{path.stem.rsplit('_', 1)[1]}" for folder in args.images for path in sorted(folder.glob("*_*.ram"))]
    if not args.image:
        raise SystemExit("FAIL: no image")

    with tempfile.TemporaryDirectory(prefix="actor_states_", dir=ROOT / "build") as tmp:
        tmp = Path(tmp)
        chains = []
        for spec in args.image:
            path, actor = spec.rsplit(":", 1)
            image, actor = Path(path).read_bytes(), int(actor, 16)
            if len(image) != 0x10000 or not 0x100000 <= actor <= 0x10F000:
                raise SystemExit(f"FAIL: invalid image or actor: {spec}")
            for state in states:
                for seed in range(args.seeds):
                    rng = random.Random(f"{Path(path).name}/{state}/{seed}")
                    ram, base = bytearray(image), actor - 0x100000
                    if state is not None:
                        struct.pack_into(">I", ram, base, state)
                    for offset, value in (item.split("=") for item in args.set):
                        struct.pack_into(">H", ram, base + int(offset, 16), int(value, 16))
                    if seed:
                        change(rng, ram, base)
                        for offset in range(RNG.start, RNG.stop - 4):
                            ram[offset] = rng.getrandbits(8)
                    chains.append({"image": bytes(ram), "actor": actor, "ram": ram, "name": f"{Path(path).name}/{seed}",
                                   "call": [int(field, 16) for field in Path(path).stem.split("_")[:2]] if args.callbacks else None,
                                   "rng": random.Random(f"pads/{state}/{seed}")})
        # Native: all chains advance together, one probe call per frame.
        cases, declined, ended, serial = [], collections.Counter(), 0, 0
        for frame in range(args.frames):
            if not chains:
                break
            batch = []
            for chain in chains:
                source, target = tmp / f"{serial}_in.bin", tmp / f"{serial}_cpp.bin"
                if press:
                    press(chain["rng"], chain["ram"])
                source.write_bytes(chain["ram"])
                batch.append((serial, chain, source, target))
                serial += 1
            listing = tmp / "list.txt"
            listing.write_text("".join(f"{s.as_posix()} {c['actor']:x} 00{CREDITS} {t.as_posix()}"
                                       + (f" {c['call'][0]:x} {c['call'][1]:x}" if args.callbacks else "") + "\n" for _, c, s, t in batch))
            command = "actorcallbackbatch" if args.callbacks else "actorsecondbatch" if args.second else "actordispatchbatch"
            result = subprocess.run([args.probe, command, p1, p2, listing], capture_output=True, text=True,
                                    check=True, timeout=120)
            rows = [line.split()[:4] for line in result.stdout.splitlines()]
            if len(rows) != len(batch):
                raise SystemExit("FAIL: the native probe stopped early")
            chains = []
            for (number, chain, source, target), (_, status, resume, drawn) in zip(batch, rows):
                actor, base = chain["actor"], chain["actor"] - 0x100000
                handler = chain["call"][0] if args.callbacks else struct.unpack_from(">I", chain["ram"], base)[0]
                if status != "0":
                    declined[(handler, "no translation" if status == "2" else "declined")] += 1
                    if args.keep_declined:
                        args.keep_declined.mkdir(parents=True, exist_ok=True)
                        (args.keep_declined / f"{handler:05x}_{actor:06x}_{number}.bin").write_bytes(chain["ram"])
                    if status != "2":   # does the original run it?
                        cases.append({"id": number, "pc": handler, "a6": actor, "in": source, "cpp": None,
                                      "a0": chain["call"][1] if args.callbacks else 0, "name": chain["name"]})
                    continue
                cases.append({"id": number, "pc": handler, "a6": actor, "in": source, "cpp": target,
                              "a0": chain["call"][1] if args.callbacks else 0,
                              "resume": int(resume, 16), "drawn": display_writes(drawn), "name": f"{chain['name']} frame {frame}"})
                after = target.read_bytes()
                if int(resume, 16) != actor:
                    ended += 1
                    continue
                ram = bytearray(after if press else chain["image"])   # a menu keeps its state outside the actor too
                ram[base:base + OBJECT_BYTES] = after[base:base + OBJECT_BYTES]
                if not press:   # the pieces it spawned are gone with the image: keep the image's list links
                    ram[base + 4:base + 0x0C] = chain["image"][base + 4:base + 0x0C]
                ram[RNG] = after[RNG]
                ram[CLOCK], ram[PARITY] = (chain["ram"][CLOCK] + 1) & 0xFF, chain["ram"][PARITY] ^ 1
                chain["ram"] = ram
                chains.append(chain)

        def reference(index):
            part, directory = cases[index::args.jobs], tmp / f"mame_{index}"
            if not part:
                return []
            for name in ("cfg", "nvram", "snap"):
                (directory / name).mkdir(parents=True)
            listing, output = directory / "cases.txt", directory / "results.txt"
            listing.write_text("".join(f"id={c['id']}\tpc={c['pc']:x}\tbank=1\ta6={c['a6']:x}\ta0={c['a0']:x}\td00046=0\td00034={CREDITS}\tstops=2472\tram_in={c['in']}"
                                       f"\tram_out={tmp / (str(c['id']) + '_mame.bin')}\tvram_out={tmp / (str(c['id']) + '_vram.bin')}\n"
                                       for c in part), encoding="utf-8")
            env = clean_reference_environment()
            env.update(MSLUG_MAME_CASES_TXT=str(listing), MSLUG_MAME_OUT_TXT=str(output))
            subprocess.run([str(args.mame), "mslug2", "-noreadconfig", "-rompath", str(args.rompath),
                            "-cfg_directory", str(directory / "cfg"), "-nvram_directory", str(directory / "nvram"),
                            "-nonvram_save", "-snapshot_directory", str(directory / "snap"), "-video", "none",
                            "-sound", "none", "-skip_gameinfo", "-nothrottle",
                            "-seconds_to_run", str(30 + len(part) // 10),
                            "-autoboot_script", str(ROOT / "tools/mame_subroutine_runner.lua"), "-autoboot_delay", "0"],
                           cwd=ROOT, env=env, check=True, capture_output=True, timeout=280)
            rows = [dict(f.split("=", 1) for f in line.split("\t") if "=" in f)
                    for line in output.read_text(encoding="utf-8").splitlines()]
            if len(rows) != len(part):
                raise SystemExit(f"FAIL: MAME returned {len(rows)} of {len(part)} cases")
            return rows

        with ThreadPoolExecutor(args.jobs) as pool:
            rows = {int(row["id"]): row for part in pool.map(reference, range(args.jobs)) for row in part}
        compared, refused, failures = collections.Counter(), collections.Counter(), {}
        for case in cases:
            row = rows[case["id"]]
            if case["cpp"] is None:
                refused[(case["pc"], "the original runs it" if row["status"] == "OK" else f"the original ends in exception {row['exception']}")] += 1
                continue
            compared[case["pc"]] += 1
            problem = None
            if row["status"] != "OK":
                problem = f"MAME status {row['status']}, exception {row.get('exception')}"
            elif int(row["a6"], 16) != case["resume"]:
                problem = f"A6 mame={row['a6']} native={case['resume']:08x}"
            elif (tmp / f"{case['id']}_vram.bin").read_bytes() != case["drawn"]:
                drawn = [(tmp / f"{case['id']}_vram.bin").read_bytes(), case["drawn"]]
                first = next(i for i in range(0, max(map(len, drawn)), 4) if drawn[0][i:i + 4] != drawn[1][i:i + 4])
                problem = (f"display write {first // 4} of {len(drawn[0]) // 4}/{len(drawn[1]) // 4}: "
                           + "/".join(d[first:first + 4].hex() or "none" for d in drawn))
            else:
                mame, native = (tmp / f"{case['id']}_mame.bin").read_bytes(), case["cpp"].read_bytes()
                if mame != native:
                    ignored = IGNORED | queued_garbage(mame)
                    wrong = [i for i in range(0x10000) if mame[i] != native[i] and i not in ignored]
                    if wrong:
                        base = case["a6"] - 0x100000
                        label = lambda i: f"+{i - base:02x}" if base <= i < base + OBJECT_BYTES else f"{0x100000 + i:06x}"
                        problem = f"{len(wrong)} bytes: " + " ".join(f"{label(i)}:{mame[i]:02x}/{native[i]:02x}" for i in wrong[:10])
            if problem:
                failures.setdefault(case["pc"], []).append(f"{case['name']} actor {case['a6']:06x}: {problem}")
    print(f"{sum(compared.values())} frames of {len(compared)} states compared, {ended} actors ended, "
          f"{sum(declined.values())} chains stopped at a native decline")
    print("  " + " ".join(f"{pc:05x}:{n}" for pc, n in sorted(compared.items())))
    for (handler, why), count in sorted(declined.items()):
        print(f"  {why}: {handler:06x} x{count}" + "".join(f"; {n} time(s) {text}" for (pc, text), n in sorted(refused.items())
                                                          if pc == handler and why == "declined"))
    if failures:
        for pc, items in sorted(failures.items())[:None if args.keep_going else 6]:
            print(f"DIFF {pc:06x}: {len(items)} of {compared[pc]} (mame/native)")
            for item in items[:3]:
                print("   " + item)
        raise SystemExit(f"FAIL: {sum(map(len, failures.values()))} frames differ from MAME")
    if not cases:
        raise SystemExit("FAIL: nothing was compared")
    print("PASS: every compared frame matches MAME work RAM, display writes and the resumed actor.")


if __name__ == "__main__":
    main()
