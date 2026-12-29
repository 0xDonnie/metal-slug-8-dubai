#!/usr/bin/env python3
"""Why does no run of the original take some ways out of a branch?

  python tools/prove_branches.py MISSING [--open FILE]     MISSING: what tools/check_branches.py --missing wrote

tools/check_branches.py compares branches by running them. For those that no run took, this looks for a reason:

- They cannot be taken, whatever is in work RAM. This follows values through the code of tools/rom_graph.py: constants, known bits and
  ranges of the registers, the actor's own fields and the stack, within a routine and from the routines it calls. Memory and what most
  tables hold count as unknown, so one without this reason may still be impossible.
- Only a sprite of a width that the ROM does not have would get there: the routine that puts sprites into the display list exists once for
  every width.
- They lead straight to `trap #$F`, with which the original stops at an error of its own. The native game declines there.
- tools/branch_reasons.txt names a reason that somebody found by reading.

`--open` writes the others. `check_branches.py --why` does all this after its comparison, and fails if MAME took a way that is proved impossible.
"""
import argparse
import collections
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import re
import struct
import sys

import rom_graph

FULL = 0xFFFFFFFF
MASK = {1: 0xFF, 2: 0xFFFF, 4: FULL}
SIZE = {"b": 1, "w": 2, "l": 4}
MOST = 24           # constants that a value remembers one by one
OBJECTS = 0x1010A4, 0x105AD8        # the list head and the pool: where an actor can be
DIFFICULTY = 0x0207EA               # returns a word of the table at A0
RANDOM = 0x2E0050                   # returns a word in D0, and writes to its own table at 0x100016 only
DEPTHS = 1, 2, 4     # calls inside calls that `follow` goes into, one try after the other
MOST_STEPS = 15000  # instructions it takes for one routine before it gives up
TRUE, FALSE, BOTH = 1, 2, 3
BASE = ("cs", "eq", "mi", "vs", "hi", "ge", "gt")
COMPARING = {"cmp", "cmpi", "cmpa", "cmpm", "tst", "btst", "bra", "jmp", "jsr", "bsr", "nop", "rts", "trap"}      # they change no register
OPPOSITE = {"cc": "cs", "ne": "eq", "pl": "mi", "vc": "vs", "ls": "hi", "lt": "ge", "le": "gt"}
REGISTERS = [f"D{i}" for i in range(8)] + [f"A{i}" for i in range(7)]
REASONS = Path(__file__).with_name("branch_reasons.txt")
SPRITES = 0x9D0DE       # bytes of sprites at the start of P2, one behind the other
WIDTHS = 0x07A9B0, 0x07AF7C, 0x07B54C, 0x07BB1C, 0x07C136, 0x07CC14, 0x07D6FA, 0x07E1E0      # the jumps by (width - 1) & 31 in 0x07A87E
CANNOT, BEHIND, SIZE_REASON, STOP = ("cannot be taken, whatever is in work RAM", "stand behind ways that cannot be taken",
                                     "need a sprite of a width that the ROM does not have", "lead straight to the original's error stop")


WIDE = ((0, 0xFF), (0, 0xFFFF), (0, FULL))
PLACE = {1: 0, 2: 1, 4: 2}


class Value:
    """What a register can hold: one of some constants, or known bits and a range of its low byte, its low word and the whole (unsigned). `entry` names
    the register whose value at the routine's entry this still is, or "A6+20" an address in the actor. `parts`: the constants its low byte and its low word can be, if the rest is unknown."""
    __slots__ = ("some", "known", "bits", "low", "entry", "parts")

    def __init__(self, some=None, known=0, bits=0, low=WIDE, entry=None, parts=(None, None)):
        if some is not None:
            some = frozenset(some)
            if len(some) > MOST:
                known, bits = FULL, next(iter(some))
                for value in some:
                    known &= ~(value ^ bits) & FULL
                low = tuple((min(value & mask for value in some), max(value & mask for value in some)) for mask in MASK.values())
                some = None
        if some is None and (free := ~known & FULL).bit_count() <= 4 and entry is None:       # so few unknown bits that each value can be named
            some, bits = {bits & known}, bits & known
            while free:
                bit = free & -free
                some |= {one | bit for one in some}
                free ^= bit
            some = frozenset(one for one in some if all(least <= one & mask <= most for mask, (least, most) in zip(MASK.values(), low))) or None
        self.some, self.known, self.bits, self.low, self.entry = some, known, bits & known, low, entry
        self.parts = (None, None) if some is not None else tuple(part if part and len(part) <= MOST else None for part in parts)

    def key(self):
        return self.some, self.known, self.bits, self.low, self.entry, self.parts

    def __eq__(self, other):
        return self.key() == other.key()

    def __hash__(self):
        return hash(self.key())

    def bounds(self, size):
        """Unsigned limits of the low `size` bytes."""
        mask = MASK[size]
        if (parts := self.part(size)) is not None:
            return min(parts), max(parts)
        least, most = self.bits & mask, (self.bits | ~self.known) & mask
        least, most = max(least, self.low[PLACE[size]][0]), min(most, self.low[PLACE[size]][1])
        return (least, most) if least <= most else (0, mask)

    def part(self, size):
        """What its low `size` bytes can be, one by one, or None."""
        if self.some is not None:
            return frozenset(value & MASK[size] for value in self.some)
        if size == 1 and self.parts[0] is None and self.parts[1] is not None:
            return frozenset(value & 0xFF for value in self.parts[1])
        return self.parts[size - 1] if size < 4 else None

    def plain(self):
        return Value(self.some, self.known, self.bits, self.low, parts=self.parts)


UNKNOWN = Value()


def join(a, b):
    if a == b:
        return a
    entry = a.entry if a.entry == b.entry else None
    if a.some is not None and b.some is not None:
        return Value(a.some | b.some, entry=entry)
    known, bits = [], []
    for value in (a, b):
        if value.some is None:
            known.append(value.known)
            bits.append(value.bits)
        else:
            for one in value.some:
                known.append(FULL)
                bits.append(one)
    both = FULL
    for k, v in zip(known, bits):
        both &= k & ~(v ^ bits[0])
    low = tuple((min(a.bounds(size)[0], b.bounds(size)[0]), max(a.bounds(size)[1], b.bounds(size)[1])) for size in (1, 2, 4))
    parts = tuple(one | other if (one := a.part(size)) is not None and (other := b.part(size)) is not None else None for size in (1, 2))
    return Value(None, both & FULL, bits[0], low, entry, parts)


def of_size(value, size):
    """The low part alone, the rest zero."""
    mask = MASK[size]
    if (parts := value.part(size)) is not None:
        return Value(parts)
    least, most = value.bounds(size)
    low = (value.bounds(1), value.bounds(min(size, 2)), (least, most))
    return Value(None, value.known | ~mask & FULL, value.bits & mask, low)


def ranged(known, bits, least, most, size):
    """A value of that size with known bits and limits."""
    low = [WIDE[0], WIDE[1], (least, most)]
    if size < 4 or most <= 0xFFFF:
        low[1] = least, most
    if size == 1 or most <= 0xFF:
        low[0] = least, most
    return Value(None, known, bits, tuple(low))


def bits_of(value):
    """The bits that are the same in every value it can have, and what they are."""
    if value.some is None:
        return value.known, value.bits
    first, known = next(iter(value.some)), FULL
    for one in value.some:
        known &= ~(one ^ first) & FULL
    return known, first & known


def merge(old, new, size):
    """A register whose low part is written."""
    if size == 4:
        return new.plain()
    mask = MASK[size]
    if old.some is not None and new.some is not None and len(old.some) * len(new.some) <= 256:
        return Value({a & ~mask | b & mask for a in old.some for b in new.some})
    (known_old, bits_old), (known_new, bits_new) = bits_of(old), bits_of(new)
    k = known_old & ~mask | known_new & mask
    v = bits_old & ~mask | bits_new & mask
    byte, word = new.bounds(1), new.part(2) if size == 2 else None
    if size == 1 and new.part(1) is not None and old.part(2) is not None and len(new.part(1)) * len(old.part(2)) <= 256:
        word = frozenset(a & 0xFF00 | b for a in old.part(2) for b in new.part(1))
    return Value(None, k & FULL, v, (byte, new.bounds(2) if size == 2 else (0, 0xFFFF), (0, FULL)), parts=(new.part(1), word))


def signed(value, size):
    value &= MASK[size]
    return value - MASK[size] - 1 if value >> 8 * size - 1 else value


def spread(value, size):
    """Signed limits of the low part."""
    if value.some is not None:
        parts = [signed(one, size) for one in value.some]
        return min(parts), max(parts)
    least, most = value.bounds(size)
    half = MASK[size] // 2 + 1
    if most < half or least >= half:
        return signed(least, size), signed(most, size)
    return -half, half - 1


def maybe(can, cannot):
    return (TRUE if can else 0) | (FALSE if cannot else 0)


def compared(a, b, size):
    """The flags of a - b. A set for each condition says whether it can hold and whether it can fail."""
    if a.some is not None and b.some is not None and len(a.some) * len(b.some) <= 400:
        flags = dict.fromkeys(BASE, 0)
        mask, top = MASK[size], 8 * size - 1
        for x in a.some:
            for y in b.some:
                x, y = x & mask, y & mask
                left, right, result = signed(x, size), signed(y, size), (x - y) & mask
                for name, holds in (("cs", x < y), ("eq", x == y), ("mi", bool(result >> top)), ("vs", not -(1 << top) <= left - right < 1 << top),
                                    ("hi", x > y), ("ge", left >= right), ("gt", left > right)):
                    flags[name] |= TRUE if holds else FALSE
        return flags
    (al, ah), (bl, bh) = a.bounds(size), b.bounds(size)
    (sl, sh), (tl, th) = spread(a, size), spread(b, size)
    equal = al <= bh and bl <= ah
    if a.some is None and b.some is not None:       # known bits can rule a constant out
        equal = equal and any((one ^ a.bits) & a.known & MASK[size] == 0 for one in b.some)
    half = MASK[size] // 2 + 1
    least, most = sl - th, sh - tl
    exact = -half <= least and most < half
    return {"cs": maybe(al < bh, ah >= bl), "eq": maybe(equal, not (al == ah == bl == bh)),
            "mi": maybe(least < 0, most >= 0) if exact else BOTH, "vs": FALSE if exact else BOTH,
            "hi": maybe(ah > bl, al <= bh), "ge": maybe(sh >= tl, sl < th), "gt": maybe(sh > tl, sl <= th)}


def tested(value, size):
    """The flags of a result that was only looked at or moved: no carry, no overflow."""
    return compared(value, Value({0}), size)


NO_FLAGS = dict.fromkeys(BASE, BOTH)


class State:
    """`links`: data register -> (offset, size, mask), bits of it that are those of an actor's field, so that a test of one tells about the other."""
    __slots__ = ("regs", "fields", "stack", "flags", "about", "stores", "links")

    def __init__(self, regs, fields, stack, flags, about, stores, links=()):
        self.regs, self.fields, self.stack, self.flags, self.about, self.stores = regs, fields, stack, flags, about, stores
        self.links = dict(links)

    def copy(self):
        return State(dict(self.regs), dict(self.fields), self.stack, dict(self.flags), self.about, self.stores, self.links)

    def same(self, other):
        return (self.regs == other.regs and self.fields == other.fields and self.stack == other.stack and self.flags == other.flags
                and self.about == other.about and self.stores == other.stores and self.links == other.links)

    def stored(self, at=None, size=0):
        """A field, or any of them, was written."""
        self.links = {name: link for name, link in self.links.items() if at is not None and (link[0] + link[1] <= at or at + size <= link[0])}


def join_states(a, b, widen):
    regs = {name: join(a.regs[name], b.regs[name]) for name in REGISTERS}
    if widen:
        regs = {name: value if value == a.regs[name] else Value(entry=value.entry) for name, value in regs.items()}
    fields = {at: join(a.fields[at], b.fields[at]) for at in a.fields.keys() & b.fields.keys()}
    if widen:
        fields = {at: value for at, value in fields.items() if value == a.fields[at]}
    stack = a.stack if a.stack == b.stack else None
    if stack is None and a.stack is not None and b.stack is not None and [size for size, _ in a.stack] == [size for size, _ in b.stack] and not widen:
        stack = tuple((size, join(x, y)) for (size, x), (_, y) in zip(a.stack, b.stack))
    return State(regs, fields, stack, {name: a.flags[name] | b.flags[name] for name in BASE}, a.about if a.about == b.about else None,
                 more(a.stores, b.stores), {name: link for name, link in a.links.items() if b.links.get(name) == link})


def more(old, new):
    """Fields of the actor that were written: a set of (offset, size), or None for anything."""
    if old is None or new is None:
        return None
    both = old | new
    return both if len(both) <= 64 else None


def number(text):
    """$1f, -$1f, or the 1 to 8 of an addq, a subq or a shift, which come without the sign."""
    if text.isdigit():
        return int(text)
    return -int(text[2:], 16) if text.startswith("-") else int(text[1:], 16)


def split(text):
    """Name, size and operands of a line of unidasm."""
    name, _, rest = text.partition(" ")
    rest = re.sub(r" ; \(\$[0-9a-f]+\)", "", rest).strip()
    base, _, size = name.partition(".")
    parts, depth, part = [], 0, ""
    for letter in rest:
        depth += (letter == "(") - (letter == ")")
        if letter == "," and not depth:
            parts.append(part.strip())
            part = ""
        else:
            part += letter
    return base, SIZE.get(size), [*parts, part.strip()] if part.strip() else parts


FIELD = re.compile(r"\((-?\$[0-9a-f]+),A6\)")
FIXED = re.compile(r"\$([0-9a-f]+)\.([wl])")
THROUGH = re.compile(r"\((?:(-?\$[0-9a-f]+),)?(A[0-5])\)\+?")


def in_actor(state, text):
    """The offset in the actor that an operand like ($4,A0) means, if A0 is known to point into it."""
    found = THROUGH.fullmatch(text)
    if not found or not (entry := state.regs[found[2]].entry) or entry[:3] != "A6+" or state.regs["A6"].entry != "A6":
        return None
    return int(entry[3:], 16) + (number(found[1]) if found[1] else 0)


def register_list(text):
    found = []
    for part in text.split("/"):
        first, _, last = part.partition("-")
        for number_ in range(int(first[1]), int((last or first)[1]) + 1):
            found.append(first[0] + str(number_))
    return found


def field(state, at, size):
    """What is known of the actor's field there, or of the wider one that it is a part of."""
    if (at, size) in state.fields:
        return state.fields[at, size]
    for wide in (2, 4):
        for before in range(0, wide - size + 1) if wide > size else ():
            if value := state.fields.get((at - before, wide)):
                shift = 8 * (wide - size - before)
                if value.part(wide) is not None:
                    return Value({one >> shift & MASK[size] for one in value.part(wide)})
                return of_size(Value(None, value.known >> shift, value.bits >> shift), size)
    return UNKNOWN


class Prover:
    def __init__(self):
        self.rom, self.graph = rom_graph.whole()
        self.code = self.graph.code
        self.lines = {address: split(self.rom.at(address)[1]) for address in self.code}
        self.flow = {address: rom_graph.flow(address, length, self.rom.at(address)[1]) for address, length in self.code.items()}
        self.summary = {}       # routine -> its state on return, None: it never returns or is not known yet
        self.callers = collections.defaultdict(set)
        self.ways = collections.defaultdict(int)        # (branch, target) -> 1 if any routine can take it
        self.targets = {call for address in self.code if (call := self.flow[address][1]) in self.code}
        self.entries = self.find_entries()      # where something else than a direct call can start: with anything in the registers

    def find_entries(self):
        """Every address that an instruction names, but for a direct call, or anything that looks like a pointer."""
        found = set()
        for address, length in self.code.items():
            text = self.rom.at(address)[1]
            if self.lines[address][0] not in ("jsr", "bsr", "jmp", "bra") and not rom_graph.CONDITIONAL.match(self.lines[address][0]):
                found |= {value for value in rom_graph.named_addresses(address, text) if value in self.code}
            if self.flow[address][2]:
                found |= {value for value in self.graph.branches_at(rom_graph.indexed(address, text)) if value in self.code}
        for source, (_, how) in self.graph.came.items():
            if how not in ("next", "branch", "call") and source in self.code and (how != "dispatch" or source not in self.targets):
                found.add(source)
        # Data that looks like a pointer into the middle of a routine is a coincidence unless its neighbours are pointers too.
        inside = {address + length for address, length in self.code.items() if address + length in self.flow[address][0]}
        p1, p2 = bytearray(rom_graph.P1.read_bytes()), rom_graph.P2.read_bytes()
        for address, length in self.code.items():       # what instructions name was looked at above
            p1[address:address + length] = b"\xFF" * length
        for call in (b"\x4E\xB9", b"\x4E\xF9"):       # JSR and JMP in code that nothing reaches
            at = -1
            while (at := p1.find(call, at + 1)) >= 0:
                p1[at:at + 6] = b"\xFF" * 6
        for rom in (p1, p2):
            for shift in (0, 2):
                end = shift + (len(rom) - shift) // 4 * 4
                values = [value if value in self.code else 0 for value, in struct.iter_unpack(">I", rom[shift:end])]
                found |= {value for at, value in enumerate(values) if value and (value not in inside or any(values[max(0, at - 2):at])
                          or any(values[at + 1:at + 3]))}
        return found

    # -- operands ---------------------------------------------------------------------------------------------------------------

    def read(self, state, text, size):
        if text[0] == "#":
            return Value({number(text[1:]) & MASK[size]})
        if text in state.regs:
            return of_size(state.regs[text], size)
        if found := FIELD.fullmatch(text):
            return field(state, number(found[1]), size)
        if (at := in_actor(state, text)) is not None:
            self.step(state, text, size)
            return field(state, at, size)
        if text == "(A7)+":
            if state.stack and state.stack[-1][0] == size:
                value = state.stack[-1][1]
                state.stack = state.stack[:-1]
                return value
            state.stack = None
            return UNKNOWN
        if text == "(A7)" and state.stack and state.stack[-1][0] == size:
            return state.stack[-1][1]
        if found := FIXED.fullmatch(text):
            at = int(found[1], 16)
            if at + size <= 0x100000:       # P1 itself
                return Value({int.from_bytes(self.rom.p1[at:at + size], "big")})
        places = self.places(state, text)
        self.step(state, text, size)
        if places and all(0 <= at and at + size <= 0x100000 for at in places):
            return Value({int.from_bytes(self.rom.p1[at:at + size], "big") for at in places})
        return UNKNOWN

    def places(self, state, text, most=4096):
        """The addresses an operand can mean, if its register holds known ones."""
        found = re.fullmatch(r"-?\((?:(-?\$[0-9a-f]+),)?(A[0-5]|PC)(?:,([DA][0-7])\.([wl]))?\)\+?", text)
        if not found or found[2] == "PC" or text[0] == "-":
            return None
        base = state.regs[found[2]].some
        if found[2] == "A5" and state.regs["A5"].entry == "A5":     # the game's code never has anything but 0x108000 there
            base = {0x108000}
        if base is None:
            return None
        starts = {one + (number(found[1]) if found[1] else 0) & FULL for one in base}
        if not found[3]:
            return starts
        index, size = state.regs[found[3]], 2 if found[4] == "w" else 4
        if index.part(size) is not None:
            steps = {signed(one, size) for one in index.part(size)}
        else:
            least, most_ = index.bounds(2)
            if size == 4 or most_ - least > most or most_ >= 0x8000:
                return None
            steps = {one for one in range(least, most_ + 1) if (one ^ index.bits) & index.known & 0xFFFF == 0}
        return {start + step & FULL for start in starts for step in steps} if len(starts) * len(steps) <= most else None

    @staticmethod
    def step(state, text, size):
        """(An)+ and -(An) move the register."""
        if found := re.fullmatch(r"-?\((A[0-6])\)\+?", text):
            if text[0] == "-" or text[-1] == "+":
                entry = state.regs[found[1]].entry or ""
                state.regs[found[1]] = (Value(entry=f"A6+{int(entry[3:], 16) + size:x}") if entry[:3] == "A6+" and text[-1] == "+" else UNKNOWN)

    def write(self, state, text, value, size):
        if text in state.regs:
            if text[0] == "A" and size == 2:        # sign extended
                value = Value({signed(one, 2) & FULL for one in value.some}) if value.some is not None else UNKNOWN
                size = 4
            if text == "A6":
                state.fields = {}
                state.stored()
            state.regs[text] = merge(state.regs[text], value, size)
            if state.about and state.about[0] == text:
                state.about = None
            return
        own = state.regs["A6"].entry == "A6"
        if (found := FIELD.fullmatch(text)) or in_actor(state, text) is not None:
            at = number(found[1]) if found else in_actor(state, text)
            self.step(state, text, size)
            state.stores = more(state.stores, {(at, size)} if own else None)
            state.fields = {key: old for key, old in state.fields.items() if key[0] + key[1] <= at or at + size <= key[0]}
            state.fields[at, size] = value.plain()
            state.stored(at, size)
        elif text == "(A6)":
            state.stores = more(state.stores, {(0, size)} if own else None)
            state.fields = {key: old for key, old in state.fields.items() if key[0] >= size or key[0] + key[1] <= 0}
            state.stored(0, size)
        elif text == "-(A7)":
            if state.stack is not None:
                state.stack += ((size, value),)
        elif text == "(A7)" or ",A7)" in text or "A7" in text:
            state.stack = None
        else:
            found = FIXED.fullmatch(text)
            places = {int(found[1], 16)} if found else self.places(state, text)
            if not places or any(OBJECTS[0] <= at + size and at < OBJECTS[1] for at in places):      # anything else may be the actor
                state.fields, state.stores = {}, None
                state.stored()
            self.step(state, text, size)
        if state.about and state.about[0] not in state.regs:
            state.about = None

    # -- one instruction ----------------------------------------------------------------------------------------------------------

    def run(self, address, state):
        """One instruction, and which registers still hold bits of a field after it."""
        name, size, ops = self.lines[address]
        links = dict(state.links)
        self.execute(address, state)
        if not links and name != "move" or name in COMPARING or rom_graph.CONDITIONAL.match(name) and name[:2] != "db":
            return
        if name == "movem" or name == "exg":
            state.links = {}
            return
        link = state.links.pop(ops[-1], None) if name[:2] != "db" else state.links.pop(ops[0], None) and None
        if name == "andi" and link and ops[0][0] == "#":        # what lies above the operand stays
            state.links[ops[-1]] = *link[:2], link[2] & (number(ops[0][1:]) | FULL ^ MASK[size])
        elif name == "move" and size and ops[-1] in state.regs and ops[-1][0] == "D" and (found := FIELD.fullmatch(ops[0])):
            state.links[ops[-1]] = number(found[1]), size, MASK[size]

    def execute(self, address, state):
        name, size, ops = self.lines[address]
        regs = state.regs
        if name in ("bra", "jmp", "nop", "rts", "trap", "jsr", "bsr") or rom_graph.CONDITIONAL.match(name) and name[:2] != "db":
            return
        if name[:2] == "db":
            regs[ops[0]] = merge(regs[ops[0]], UNKNOWN, 2)
            if state.about and state.about[0] == ops[0]:
                state.about = None
            return
        if name in ("ori", "andi", "eori") and ops[-1] in ("CCR", "SR"):
            value = number(ops[0][1:])
            if name == "ori" and value == 1:
                state.flags.update(cs=TRUE, hi=FALSE)
            elif name == "andi" and value & 0xFF == 0xFE and ops[-1] == "CCR":
                state.flags.update(cs=FALSE, hi={TRUE: FALSE, FALSE: TRUE, BOTH: BOTH}[state.flags["eq"]])
            else:
                state.flags = dict(NO_FLAGS)
            state.about = None
            return
        if name in ("moveq", "move", "movea") and len(ops) == 2 and ("SR" in ops or "CCR" in ops or "USP" in ops):
            if ops[1] in ("SR", "CCR"):
                self.read(state, ops[0], 2)
                state.flags, state.about = dict(NO_FLAGS), None
            else:
                self.write(state, ops[1], UNKNOWN, 2)
            return
        if name == "moveq":
            value = Value({signed(number(ops[0][1:]), 1) & FULL})
            self.write(state, ops[1], value, 4)
            state.flags, state.about = tested(value, 4), None
            return
        if name in ("move", "movea") and size:
            value = self.read(state, ops[0], size)
            self.write(state, ops[1], value, size)
            if name == "move" and ops[1][0] != "A":
                state.flags = tested(value, size)
                state.about = (ops[1], size, 0) if ops[1] in regs or FIELD.fullmatch(ops[1]) else None
            if size == 4 and ops[0] in regs and ops[1] in regs and ops[0] != ops[1]:
                regs[ops[1]] = regs[ops[0]].plain() if regs[ops[0]].entry is None else Value(entry=regs[ops[0]].entry)
            return
        if name == "lea":
            target = re.search(r"; \(\$([0-9a-f]+)\)", self.rom.at(address)[1])
            found = FIXED.fullmatch(ops[0])
            at = int(target[1], 16) if target and "PC" in ops[0] and "PC,D" not in ops[0] else int(found[1], 16) if found else None
            if (own := FIELD.fullmatch(ops[0])) and regs["A6"].entry == "A6" and number(own[1]) >= 0:
                self.write(state, ops[1], UNKNOWN, 4)
                regs[ops[1]] = Value(entry=f"A6+{number(own[1]):x}")
                return
            places = {at} if at is not None else self.places(state, ops[0], 256)
            self.write(state, ops[1], Value(places) if places else UNKNOWN, 4)
            return
        if name == "pea":
            self.write(state, "-(A7)", UNKNOWN, 4)
            return
        if name == "movem":
            if ops[1] == "-(A7)":
                for register in reversed(register_list(ops[0])):
                    if state.stack is not None:
                        state.stack += ((size, of_size(regs[register], size) if size == 2 else regs[register]),)
            elif ops[0] == "(A7)+":
                for register in register_list(ops[1]):
                    if state.stack and state.stack[-1][0] == size:
                        value = state.stack[-1][1]
                        state.stack = state.stack[:-1]
                        if size == 2:
                            value = Value({signed(one, 2) & FULL for one in value.some}) if value.some is not None else merge(UNKNOWN, value, 2)
                    else:
                        value, state.stack = UNKNOWN, None
                    if register == "A6" and value.entry != "A6":
                        state.fields = {}
                    regs[register] = value
            elif re.match(r"[DA]\d", ops[1]) and "(" not in ops[1]:
                for register in register_list(ops[1]):
                    regs[register] = UNKNOWN
                self.step(state, ops[0], size)
                if "A6" in register_list(ops[1]) or "A7" in ops[0]:
                    state.fields, state.stack = {}, None
            elif (found := FIELD.fullmatch(ops[1])) or in_actor(state, ops[1]) is not None:
                at = number(found[1]) if found else in_actor(state, ops[1])
                for place, register in enumerate(register_list(ops[0])):
                    where = at + place * size
                    self.write(state, f"({'-' if where < 0 else ''}${abs(where):x},A6)", self.read(state, register, size), size)
            else:
                state.stores, state.fields = None, {}
                state.stored()
                self.step(state, ops[1], size)
                if "A7" in ops[1]:
                    state.stack = None
            state.about = None
            return
        if name in ("tst", "cmp", "cmpi", "cmpa") and size:
            if name == "tst":
                value = self.read(state, ops[0], size)
                state.flags, state.about = tested(value, size), (ops[0], size, 0)
                return
            right, left = self.read(state, ops[0], size), None
            if name == "cmpa":
                left = regs.get(ops[1], UNKNOWN)
                if size == 2:
                    right = Value({signed(one, 2) & FULL for one in right.some}) if right.some is not None else UNKNOWN
                size = 4
            else:
                left = self.read(state, ops[1], size)
            state.flags = compared(left, right, size)
            only = next(iter(right.some)) if right.some is not None and len(right.some) == 1 else None
            state.about = (ops[1], size, only) if only is not None and (ops[1] in regs or FIELD.fullmatch(ops[1])) else None
            return
        if name in ("btst", "bset", "bclr", "bchg"):
            size = 4 if ops[1] in regs else 1
            value = self.read(state, ops[1], size)
            bit = 1 << (number(ops[0][1:]) & (31 if size == 4 else 7)) if ops[0][0] == "#" else None
            zero = BOTH
            if bit is not None:
                if value.some is not None:
                    zero = maybe(any(not one & bit for one in value.some), any(one & bit for one in value.some))
                elif value.known & bit:
                    zero = FALSE if value.bits & bit else TRUE
            old = state.flags
            state.flags = {**old, "eq": zero, "hi": BOTH, "gt": BOTH}
            if name != "btst":
                new = UNKNOWN
                if bit is not None:
                    change = {"bset": lambda v: v | bit, "bclr": lambda v: v & ~bit, "bchg": lambda v: v ^ bit}[name]
                    if value.some is not None:
                        new = Value({change(one) & FULL for one in value.some})
                    elif name == "bchg":
                        new = Value(None, value.known, value.bits ^ bit & value.known)
                    else:
                        new = Value(None, value.known | bit, value.bits | bit if name == "bset" else value.bits & ~bit)
                self.write(state, ops[1], new, size)
            state.about = (ops[1], size, bit, "bit") if name == "btst" and bit is not None and (ops[1] in regs or FIELD.fullmatch(ops[1])) else None
            return
        if len(name) == 3 and name[0] == "s" and name[1:] in (*BASE, *OPPOSITE) or name in ("st", "sf"):
            can = TRUE if name == "st" else FALSE if name == "sf" else self.condition(state, name[1:])
            self.write(state, ops[0], Value({one for one, way in ((0xFF, TRUE), (0, FALSE)) if can & way} or {0, 0xFF}), 1)
            state.about = None
            return
        if name == "clr":
            self.write(state, ops[0], Value({0}), size)
            state.flags, state.about = tested(Value({0}), size), None
            return
        if name == "swap":
            value = regs[ops[0]]
            turn = lambda one: (one << 16 | one >> 16) & FULL
            new = Value({turn(one) for one in value.some}) if value.some is not None else Value(None, turn(value.known), turn(value.bits))
            regs[ops[0]] = new
            state.flags, state.about = tested(new, 4), (ops[0], 4, 0)
            return
        if name == "ext" and size:
            half = size // 2
            value = regs[ops[0]]
            if value.some is not None:
                new = Value({signed(one, half) & MASK[size] for one in value.some})
            else:
                least, most = value.bounds(half)
                top = 1 << 8 * half - 1
                new = merge(Value({0}), of_size(value, half), half) if most < top else UNKNOWN
                new = of_size(new, size)
            self.write(state, ops[0], new, size)
            state.flags, state.about = tested(new, size), (ops[0], size, 0)
            return
        if name == "exg":
            regs[ops[0]], regs[ops[1]] = regs[ops[1]], regs[ops[0]]
            state.about = None
            if "A6" in ops:
                state.fields = {}
            return
        if name in ("add", "addi", "addq", "sub", "subi", "subq", "adda", "suba", "and", "andi", "or", "ori", "eor", "eori", "asl", "asr", "lsl",
                    "lsr", "neg", "not", "mulu") and size:
            if len(ops) == 1:       # neg, not, and shifts of memory
                right, target = Value({1}) if name in ("asl", "asr", "lsl", "lsr") else None, ops[0]
            else:
                right, target = self.read(state, ops[0], size if name[0] in "aeosm" and name not in ("asl", "asr") else 4), ops[1]
            wide = 4 if name in ("adda", "suba") or target[0] == "A" and target in regs or name == "mulu" else size
            if wide == 4 and size == 2 and right is not None and name != "mulu":
                right = Value({signed(one, 2) & FULL for one in right.some}) if right.some is not None else UNKNOWN
            left = self.read(state, target, size if name == "mulu" else wide)
            new, flags = self.reckon(name, left, right, wide)
            if state.stack is not None and target == "A7":
                state.stack = None
            entry = regs[target].entry or "" if target in regs else ""
            self.write(state, target, new, wide)
            if entry[:3] == "A6+" and name in ("addq", "adda", "subq", "suba") and right.some is not None and len(right.some) == 1:
                by = signed(next(iter(right.some)), 4)
                if (at := int(entry[3:], 16) + (by if name[0] == "a" else -by)) >= 0:
                    regs[target] = Value(entry=f"A6+{at:x}")
            if not (target in regs and target[0] == "A"):
                state.flags = flags
                state.about = None
                if target in regs or FIELD.fullmatch(target):       # and, or, eor and not clear the overflow and the carry, as a test does
                    state.about = (target, wide, 0) if name in ("and", "andi", "or", "ori", "eor", "eori", "not") else (target, wide, 0, "result")
            return
        if name == "divu" and ops[1] in regs:
            by, left = self.read(state, ops[0], 2), regs[ops[1]]
            (least, most), (lower, upper) = by.bounds(2), left.bounds(4)
            new = UNKNOWN
            if by.some is not None and left.some is not None and least and all(a // (b & 0xFFFF) <= 0xFFFF for a in left.some for b in by.some):
                new = Value({a % (b & 0xFFFF) << 16 | a // (b & 0xFFFF) for a in left.some for b in by.some})
            elif least and upper // least <= 0xFFFF:        # else it may overflow and change nothing
                quotient = lower // most, upper // least
                new = Value(None, ~((1 << (most - 1).bit_length()) - 1) << 16 & FULL, 0, ((0, min(0xFF, quotient[1])), quotient, (0, FULL)))
            self.write(state, ops[1], new, 4)
            state.flags, state.about = dict(NO_FLAGS), None
            return
        # Anything else: its target and the flags are unknown.
        for text in ops:
            if text in regs:
                self.write(state, text, UNKNOWN, 4)
            elif "(" in text or "$" in text and text[0] != "#":
                state.stores, state.fields = None, {}
                state.stored()
                self.step(state, text, 4)
                if "A7" in text:
                    state.stack = None
        state.flags, state.about = dict(NO_FLAGS), None

    def reckon(self, name, left, right, size):
        """The result of an operation, and its flags."""
        mask, top = MASK[size], 8 * size - 1
        kind = name.rstrip("iqa") if name not in ("mulu",) else name
        if name in ("add", "addi", "addq", "adda"):
            kind = "add"
        elif name in ("sub", "subi", "subq", "suba"):
            kind = "sub"
        ways = [one & mask for one in left.some] if left.some is not None else None
        others = [one for one in right.some] if right is not None and right.some is not None else None if right is not None else [0]
        if ways is not None and others is not None and len(ways) * len(others) <= 256:
            flags, results = dict.fromkeys(BASE, 0), set()
            for x in ways:
                for y in others:
                    carry, over = False, False
                    if kind == "add":
                        y &= mask
                        total = x + y
                        carry, over = total > mask, not -(1 << top) <= signed(x, size) + signed(y, size) < 1 << top
                    elif kind in ("sub", "neg"):
                        x, y = (0, x) if kind == "neg" else (x, y & mask)
                        total = x - y
                        carry, over = x < y, not -(1 << top) <= signed(x, size) - signed(y, size) < 1 << top
                    elif kind in ("and", "or", "eor", "not"):
                        total = {"and": x & y, "or": x | y, "eor": x ^ y, "not": ~x}[kind]
                    elif kind == "mulu":
                        total = (x & 0xFFFF) * (y & 0xFFFF)
                    else:
                        y &= 63
                        if kind in ("lsl", "asl"):
                            total = x << y
                            carry = bool(y and total >> top + 1 & 1)
                            over = kind == "asl"    # not worked out: see below
                        else:
                            source = signed(x, size) if kind == "asr" else x
                            total = source >> y
                            carry = bool(y and source >> y - 1 & 1)
                    total &= mask
                    results.add(total)
                    negative = bool(total >> top)
                    for flag, holds in (("cs", carry), ("eq", total == 0), ("mi", negative), ("vs", over), ("hi", not carry and total != 0),
                                        ("ge", negative == over), ("gt", negative == over and total != 0)):
                        flags[flag] |= TRUE if holds else FALSE
                    if kind == "asl":
                        flags.update(vs=BOTH, ge=BOTH, gt=BOTH)
            return Value(results), flags
        unknown = dict(NO_FLAGS)
        if kind in ("and", "or", "eor") and (left.some is None or right.some is None):
            (lk, lb), (rk, rb) = bits_of(left), bits_of(right)
            if kind == "and":
                known, bits = lk & rk | lk & ~lb | rk & ~rb, lb & rb
            elif kind == "or":
                known, bits = lk & rk | lk & lb | rk & rb, lb | rb
            else:
                known, bits = lk & rk, lb ^ rb
            new = of_size(Value(None, known & FULL, bits), size)
            if kind == "and":
                most = min(left.bounds(size)[1], right.bounds(size)[1])
                new = ranged(new.known, new.bits, 0, most, size)
            return new, tested(new, size)
        if kind in ("lsr", "lsl", "asl") and others is not None and len(others) == 1 and left.some is None:
            by = others[0] & 63
            known, bits = bits_of(of_size(left, size))
            if kind == "lsr":
                new = Value(None, known >> by | ~(mask >> by) & FULL, bits >> by)
            else:
                new = Value(None, (known << by | (1 << by) - 1) & mask | ~mask & FULL, bits << by & mask)
            new = of_size(new, size)
            flags = tested(new, size)
            flags.update(cs=BOTH, hi=BOTH, vs=BOTH, ge=BOTH, gt=BOTH)
            if by == 0:
                flags = tested(new, size)
            return new, flags
        if kind == "add" and right is not None and not (right.some is not None and len(right.some) == 1):
            (al, ah), (bl, bh) = left.bounds(size), right.bounds(size)
            if ah + bh <= mask:
                new = ranged(~mask & FULL | 1 & left.known & right.known, (left.bits ^ right.bits) & 1, al + bl, ah + bh, size)
                return new, {**unknown, "cs": FALSE}
        if kind in ("add", "sub") and right.some is not None and len(right.some) == 1:
            by = signed(next(iter(right.some)), size) * (1 if kind == "add" else -1)
            least, most = left.bounds(size)
            if 0 <= least + by and most + by <= mask:
                new = ranged(~mask & FULL, 0, least + by, most + by, size)
                flags = dict(NO_FLAGS)
                if kind == "sub":
                    flags = compared(of_size(left, size), Value({by * -1 & mask}), size)
                return new, flags
        if kind == "neg" and left.bounds(size)[0] > 0:
            least, most = left.bounds(size)
            new = ranged(~mask & FULL, 0, mask + 1 - most, mask + 1 - least, size)
            return new, {**compared(Value({0}), of_size(left, size), size), "vs": BOTH, "ge": BOTH, "gt": BOTH}
        if kind == "mulu":
            (al, ah), (bl, bh) = left.bounds(2), right.bounds(2)
            new = ranged(0, 0, al * bl, ah * bh, 4)
            return new, tested(new, 4)
        if kind == "sub":
            (al, ah), (bl, bh) = left.bounds(size), right.bounds(size)
            if al >= bh:
                return ranged(~mask & FULL, 0, al - bh, ah - bl, size), compared(of_size(left, size), of_size(right, size), size)
            return UNKNOWN, compared(of_size(left, size), of_size(right, size), size)
        return UNKNOWN, unknown

    @staticmethod
    def condition(state, name):
        if name in state.flags:
            return state.flags[name]
        can = state.flags[OPPOSITE[name]]
        return (can & 1) << 1 | can >> 1

    def narrow(self, state, name, holds):
        """What a taken way out says about the flags and the value that was compared. None: it cannot be taken."""
        base, truth = (name, holds) if name in BASE else (OPPOSITE[name], not holds)
        way = TRUE if truth else FALSE
        if not state.flags[base] & way:
            return None
        state.flags[base] = way
        if base == "eq" and truth:
            state.flags.update(hi=FALSE, gt=FALSE)
        if base in ("hi", "gt") and truth:
            state.flags["eq"] = FALSE
        if base == "cs" and truth:
            state.flags["hi"] = FALSE
        if not state.about:
            return state
        where, size, other = state.about[:3]
        old = state.regs.get(where)
        if old is None:
            found = FIELD.fullmatch(where)
            if not found:
                return state
            old = field(state, number(found[1]), size)
        if state.about[3:] == ("result",) and base not in ("eq", "mi"):     # of a sum or a shift only these two flags are like a test's
            return state
        if state.about[3:] == ("bit",):     # a single bit: clear if "equal"
            if base == "eq":
                if old.some is not None:
                    left = {one for one in old.some if bool(one & other) != truth}
                    if not left:
                        return None
                    new = Value(left, entry=old.entry)
                else:
                    parts = tuple(part and (frozenset(one for one in part if bool(one & other) != truth) if other <= MASK[at + 1] else part)
                                  for at, part in enumerate(old.parts))
                    if any(part is not None and not part for part in parts):
                        return None
                    new = Value(None, old.known | other, old.bits & ~other if truth else old.bits | other, old.low, old.entry, parts)
                self.put(state, where, new, size)
                return state if self.tell(state, where) else None
            return state
        mask = MASK[size]
        test = {"eq": lambda v: v & mask == other & mask, "cs": lambda v: v & mask < other & mask, "hi": lambda v: v & mask > other & mask,
                "ge": lambda v: signed(v, size) >= signed(other, size), "gt": lambda v: signed(v, size) > signed(other, size)}.get(base)
        if test is None:        # mi: the sign of the difference; the same as of the value if that is compared with 0
            if base != "mi" or other & mask:
                return state
            test = lambda v: signed(v, size) < 0
        if old.some is not None:
            left = {one for one in old.some if test(one) == truth}
            if not left:
                return None
            new = Value(left, entry=old.entry)
        else:
            parts = list(old.parts)
            if size < 4 and old.part(size) is not None:
                kept = frozenset(one for one in old.part(size) if test(one) == truth)
                if not kept:
                    return None
                parts[size - 1] = kept
            least, most = old.bounds(size)
            limit, half = other & mask, mask // 2 + 1
            if base == "eq":
                if truth:
                    new = merge(old, Value({limit}), size)
                    new.entry = old.entry
                    self.put(state, where, new, size)
                    return state if self.tell(state, where) else None
                least, most = least + (least == limit), most - (most == limit)
            elif base == "cs":
                least, most = (least, min(most, limit - 1)) if truth else (max(least, limit), most)
            elif base == "hi":
                least, most = (max(least, limit + 1), most) if truth else (least, min(most, limit))
            else:
                bound = 0 if base == "mi" else signed(limit, size) + (base == "gt")
                above = truth if base != "mi" else not truth        # value >= bound
                if above and bound >= 0:
                    least, most = max(least, bound), min(most, half - 1)
                elif not above and bound <= 0:
                    least, most = max(least, half), min(most, (bound - 1) & mask)
                elif above and least >= half:
                    least = max(least, bound & mask)
                elif not above and most < half:
                    most = min(most, bound - 1)
            if least > most:
                return None
            low = list(old.low)
            low[PLACE[size]] = (least, most)
            new = Value(None, old.known, old.bits, tuple(low), old.entry, tuple(parts))
        self.put(state, where, new, size)
        return state if self.tell(state, where) else None

    @staticmethod
    def tell(state, where):
        """What is now known of a register that holds bits of a field is known of the field. False: they contradict each other."""
        at, size, mask = state.links.get(where, (0, 0, 0))
        if not mask:
            return True
        value, old = state.regs[where], state.fields.get((at, size), UNKNOWN)
        known, bits = (value.known, value.bits) if value.some is None else bits_of(value)
        known &= mask
        if old.some is not None:
            left = {one for one in old.some if not (one ^ bits) & known}
            if not left:
                return False
            new = Value(left)
        elif (old.bits ^ bits) & old.known & known:
            return False
        else:
            low = list(old.low)
            if mask == MASK[size]:
                (least, most), (lower, upper) = low[PLACE[size]], value.bounds(size)
                if max(least, lower) > min(most, upper):
                    return False
                low[PLACE[size]] = max(least, lower), min(most, upper)
            new = Value(None, old.known | known, old.bits | bits & known, tuple(low))
        state.fields[at, size] = new
        return True

    @staticmethod
    def put(state, where, value, size):
        if where in state.regs:
            state.regs[where] = value
        else:
            state.fields[number(FIELD.fullmatch(where)[1]), size] = value.plain()

    # -- routines -----------------------------------------------------------------------------------------------------------------

    def after_call(self, state, target):
        """The state behind a call, or None if the routine does not return."""
        if target is None or target not in self.code:       # through a register, or the system ROM
            state.regs = {name: UNKNOWN if name != "A6" else value for name, value in state.regs.items()}
            state.regs["A6"] = UNKNOWN
            state.links = {}
            state.fields, state.flags, state.about, state.stores = {}, dict(NO_FLAGS), None, None
            return state
        if target == DIFFICULTY and state.regs["A0"].some is not None and max(state.regs["A0"].some) < 0xFFE00:
            words = set()
            for table in state.regs["A0"].some:
                words |= self.difficulty_words(table)
            state.regs["D0"] = merge(UNKNOWN, Value(words), 2)
            state.links = {}
            for name in ("D1", "D2", "D3", "D4", "D5", "D6", "D7", "A0", "A1", "A2", "A3", "A4"):
                state.regs[name] = UNKNOWN
            state.flags, state.about = dict(NO_FLAGS), None
            return state
        if target == RANDOM:
            state.regs["D0"] = merge(state.regs["D0"], UNKNOWN, 2)
            state.links.pop("D0", None)
            state.regs.update(A3=UNKNOWN, A4=UNKNOWN, A5=Value({0x108000}))
            state.flags, state.about = dict(NO_FLAGS), None
            return state
        left = self.summary.get(target)
        if left is None:
            return None
        old = dict(state.regs)
        state.links = {name: link for name, link in state.links.items() if left.regs[name].entry == name and left.regs["A6"].entry == "A6"
                       and left.stores is not None and all(link[0] + link[1] <= at or at + size <= link[0] for at, size in left.stores)}
        for name in REGISTERS:
            value = left.regs[name]
            if value.entry and value.entry[2:]:         # an address in the callee's actor, which may be another
                state.regs[name] = value if old["A6"].entry == "A6" else UNKNOWN
            else:
                state.regs[name] = old[value.entry] if value.entry else value
        if left.stores is None or left.regs["A6"].entry != "A6":
            state.fields = {}
        else:
            state.fields = {key: value for key, value in state.fields.items()
                            if all(key[0] + key[1] <= at or at + size <= key[0] for at, size in left.stores)}
        stores = left.stores if not left.stores or old["A6"].entry == "A6" else None
        if left.stack != ():        # it takes something of the caller's off the stack, or that is not known
            state.stack = None
        state.flags, state.about, state.stores = dict(left.flags), None, more(state.stores, stores)
        return state

    def difficulty_words(self, table):
        """Every word that 0x0207EA can return from a table: by players, difficulty and the actor's +0x66 (see reconstruction.md)."""
        p1 = self.rom.p1
        steps = max(1, bin(p1[table + 1]).count("1"))
        if p1[table] != 2:
            places = range(table + 2, table + 2 + steps * 16, 2)
        else:
            places = [table + 2 + (row << 4) + steps * 8 + step for row in p1[table + 2:table + 2 + steps * 8] for step in range(0, 16, 2)]
        return {int.from_bytes(p1[at:at + 2], "big") for at in places}

    def inline(self, state, call, chain):
        """What a call leaves for exactly these values: a state for each carry it can return with."""
        self.steps += 1
        if call not in self.code or call in (DIFFICULTY, RANDOM) or call in chain or len(chain) > self.depth or self.summary.get(call) is None:
            left = self.after_call(state, call)
            return {None: left} if left else {}
        inner = state.copy()
        inner.stack, inner.about = (), None
        left = self.follow(call, inner, chain + (call,))
        for one in left.values():
            one.stack = state.stack if one.stack == () else None
            one.about = None
        return left

    def follow(self, entry, start, chain, ways=None):
        """As `analyse`, but with the routines that it calls followed anew from every call, and the paths behind a call kept apart by the
        carry that it returned. For few routines: it takes long. `ways` gets what the routine's own branches can do."""
        states = {(entry, None, None): start}
        visits, todo, returned = collections.Counter(), [(entry, None, None)], {}
        while todo:
            place = todo.pop()
            address, carry = place[:2]
            state = states[place].copy()
            self.steps += 1
            if self.steps > MOST_STEPS:
                raise TimeoutError
            onwards, call, unknown = self.flow[address]
            name = self.lines[address][0]
            is_call = name in ("jsr", "bsr")
            self.run(address, state)
            for carry, state in (self.inline(state, call, chain) if is_call else {carry: state}).items():
                if name in ("rts", "rte", "rtr") or unknown and not is_call or name == "jmp" and not onwards or \
                        name in ("bra", "jmp") and onwards and onwards[0] not in self.code:
                    if name != "rts":
                        state = State(dict.fromkeys(REGISTERS, UNKNOWN), {}, None, dict(NO_FLAGS), None, None)
                    way = {TRUE: 1, FALSE: 0, BOTH: None}[state.flags["cs"]]
                    returned[way] = state if way not in returned else join_states(returned[way], state, False)
                    continue
                conditional = rom_graph.CONDITIONAL.match(name)
                for index, target in enumerate(onwards):
                    if target not in self.code:
                        continue
                    out = state if len(onwards) == 1 else state.copy()
                    if conditional and name[:2] != "db":
                        out = self.narrow(out, name[1:], index == 1)
                        if out is None:
                            continue
                    if conditional and ways is not None:
                        ways.add((address, target))
                    key = target, carry, self.asked(out, target)
                    if key in states:
                        visits[key] += 1
                        out = join_states(states[key], out, visits[key] > 12)
                        if out.same(states[key]):
                            continue
                    states[key] = out
                    if key not in todo:
                        todo.append(key)
        return returned

    def asked(self, state, address):
        """The flag that the instruction there passes on or tests: paths that meet at it with different answers are kept apart."""
        name = self.lines[address][0]
        if name == "rts":
            return state.flags["cs"]
        return self.condition(state, name[1:]) if rom_graph.CONDITIONAL.match(name) and name[:2] != "db" else None

    def closer(self, entry):
        """What the branches of one routine can do, with every call followed."""
        possible = {(address, target) for address in self.own(entry) for target in self.flow[address][0]}
        for self.depth in DEPTHS:
            ways, self.steps = set(), 0
            try:
                self.follow(entry, self.anything() if entry in self.entries else self.given[entry].copy(), (entry,), ways)
            except TimeoutError:
                break
            possible &= ways
        return possible

    def look_closer(self, doubtful, jobs):
        """Follow the routines that hold these ways out with every call inlined; the ways that turn out impossible are noted as such."""
        holding = collections.defaultdict(set)
        wanted = {address for address, _ in doubtful}
        for entry in self.entries | self.given.keys():
            for address in self.own(entry) & wanted:
                holding[entry].add(address)
        with ProcessPoolExecutor(jobs, initializer=share, initargs=(self,)) as pool:
            possible = {way for ways in pool.map(closer, sorted(holding), chunksize=4) for way in ways}
        for way in doubtful:
            if way not in possible:
                self.ways.pop(way, None)

    def own(self, entry):
        """The instructions of a routine, without those that it calls."""
        seen, todo = set(), [entry]
        while todo:
            address = todo.pop()
            if address in seen or address not in self.code:
                continue
            seen.add(address)
            todo += self.flow[address][0]
        return seen

    def analyse(self, entry, start=None):
        """Follow the routine until nothing changes; its joined state at the returns. With a state to start from, note the ways taken
        and what it passes to the routines that it calls."""
        note = start is not None
        states = {entry: start or self.anything()}
        visits, todo, returned = collections.Counter(), [entry], None
        while todo:
            address = todo.pop()
            state = states[address].copy()
            onwards, call, unknown = self.flow[address]
            name = self.lines[address][0]
            is_call = name in ("jsr", "bsr")
            self.run(address, state)
            if is_call:
                if note and call in self.code and call not in self.entries:
                    self.passes(call, state)
                self.callers[call].add(entry)
                state = self.after_call(state, call)
                if state is None:
                    continue
            if name in ("rts", "rte", "rtr") or unknown and not is_call or name == "jmp" and not onwards or \
                    name in ("bra", "jmp") and onwards and onwards[0] not in self.code:
                if name != "rts":       # on to somewhere unknown, which may return anything
                    state = State(dict.fromkeys(REGISTERS, UNKNOWN), {}, None, dict(NO_FLAGS), None, None)
                returned = state if returned is None else join_states(returned, state, False)
                continue
            conditional = rom_graph.CONDITIONAL.match(name)
            for index, target in enumerate(onwards):
                if target not in self.code:
                    continue
                out = state if len(onwards) == 1 else state.copy()
                if conditional and name[:2] != "db":
                    out = self.narrow(out, name[1:], index == 1)
                    if out is None:
                        continue
                if conditional and note:
                    self.ways[address, target] = 1
                if target not in states:
                    states[target] = out
                else:
                    visits[target] += 1
                    joined = join_states(states[target], out, visits[target] > 12)
                    if joined.same(states[target]):
                        continue
                    states[target] = joined
                if target not in todo:
                    todo.append(target)
        return returned

    @staticmethod
    def anything():
        return State({name: Value(entry=name) for name in REGISTERS}, {}, (), dict(NO_FLAGS), None, frozenset())

    def passes(self, target, state):
        """Join a call's registers and the fields of the same actor with those of the other calls of that routine."""
        given = state.copy()
        for name, value in given.regs.items():
            keep = name == "A6" or name == "A5" and (value.entry == "A5" or value.some == {0x108000})
            inside = value.entry and value.entry[2:] and state.regs["A6"].entry == "A6"     # an address in the actor stays one
            given.regs[name] = Value(entry=name) if keep else value if inside else value.plain()
        given.stack, given.flags, given.about, given.stores = (), dict(NO_FLAGS), None, frozenset()
        old = self.given.get(target)
        if old is not None:
            self.times[target] += 1
            given = join_states(old, given, self.times[target] > 12)
            if given.same(old):
                return
        self.given[target] = given
        if target not in self.again:
            self.again.append(target)

    def solve(self):
        """Summaries first: a routine is done again whenever one that it calls is found to return more. Then from every entry down through
        the calls, again whenever a routine is passed something new."""
        targets = self.targets
        todo, waiting = collections.deque(sorted(targets)), set(targets)
        rounds = collections.Counter()
        while todo:
            entry = todo.popleft()
            waiting.discard(entry)
            rounds[entry] += 1
            left = self.analyse(entry)
            old = self.summary.get(entry)
            if left is not None and old is not None:
                left = join_states(old, left, rounds[entry] > 8)
            if left is None or old is not None and left.same(old):
                continue
            self.summary[entry] = left
            for caller in self.callers[entry]:
                if caller not in waiting and caller in targets:
                    waiting.add(caller)
                    todo.append(caller)
        self.given, self.times, self.again = {}, collections.Counter(), collections.deque()
        for entry in sorted(self.entries):
            self.analyse(entry, self.anything())
        while self.again:
            entry = self.again.popleft()
            self.analyse(entry, self.given[entry].copy())

    def reached(self, impossible, unused):
        """Every instruction that something leads to without these ways out of a branch and these rows of the jump tables."""
        tables = {address: self.graph.branches_at(rom_graph.indexed(address, self.rom.at(address)[1])) for address in self.code if self.flow[address][2]}
        rows = {row for table in tables.values() for row in table}
        seen, todo = set(), [entry for entry in self.entries if entry not in rows]
        while todo:
            address = todo.pop()
            if address in seen or address not in self.code:
                continue
            seen.add(address)
            onwards, call, _ = self.flow[address]
            todo += [target for target in onwards if (address, target) not in impossible]
            todo += [row for row in tables.get(address, ()) if row not in unused]
            if call is not None:
                todo.append(call)
        return seen

    def impossible(self):
        found = []
        for address in self.code:
            onwards = self.flow[address][0]
            if rom_graph.CONDITIONAL.match(self.lines[address][0]):
                found += [(address, target) for target in onwards if target != address and not self.ways.get((address, target))]
        return sorted(found)


SHARED = []         # the prover, in a process that helps


def share(prover):
    SHARED.append(prover)


def closer(entry):
    return SHARED[0].closer(entry)


def sprite_widths():
    """The widths, in tiles, of all parts of all sprites."""
    p2, at, widths = rom_graph.P2.read_bytes(), 0, set()
    while at < SPRITES:
        parts = p2[at]
        at += 2
        for _ in range(parts):
            widths.add(p2[at + 4])
            at += 6 + 2 * p2[at + 4] * p2[at + 5]
    if at != SPRITES:
        raise SystemExit("FAIL: the sprites do not end where they should")
    return widths


def named_reasons(path=REASONS):
    """[(reason, ways, ranges of branches)] of the text file."""
    found = []
    for line in path.read_text(encoding="utf-8").splitlines() if path.exists() else []:
        if line.startswith(":"):
            found.append((line[1:].strip(), set(), []))
        elif line.strip() and line[0] != "#":
            for part in line.split():
                if ">" in part:
                    found[-1][1].add(tuple(int(one, 16) for one in part.split(">")))
                else:
                    found[-1][2].append(tuple(int(one, 16) for one in part.split("-")))
    return found


def why(missing, jobs=9, taken=()):
    """({way: reason} for those of the missing ways that have one, the ways taken that are proved impossible)."""
    prover = Prover()
    prover.solve()
    impossible = set(prover.impossible())
    reasons = {way: CANNOT for way in missing if way in impossible}
    widths, width_rows = sprite_widths(), set()
    for jump in WIDTHS:
        rows = prover.graph.branches_at(rom_graph.indexed(jump, prover.rom.at(jump)[1]))[:32]
        width_rows |= {row for place, row in enumerate(rows) if place + 1 not in widths}

    def stops(address):
        for _ in range(12):
            if address not in prover.code or prover.lines[address][0] == "trap":
                return address in prover.code
            onwards = prover.flow[address][0]
            if len(onwards) != 1:
                return False
            address = onwards[0]
        return False
    without_sizes = prover.reached(impossible, width_rows)
    for way in missing:
        if way not in reasons and way[0] not in without_sizes:
            reasons[way] = SIZE_REASON
        elif way not in reasons and stops(way[1]):
            reasons[way] = STOP
    prover.look_closer([way for way in missing if way not in reasons], jobs)
    impossible = set(prover.impossible())
    reached = prover.reached(impossible, set())
    for way in missing:
        if way in impossible:
            reasons[way] = CANNOT
        elif way not in reasons and way[0] not in reached:
            reasons[way] = BEHIND
    for reason, ways, ranges in named_reasons():
        for way in missing:
            if way not in reasons and (way in ways or any(first <= way[0] <= last for first, last in ranges)):
                reasons[way] = reason
    return reasons, sorted(way for way in taken if way in impossible or prover.flow.get(way[0]) and way[0] not in reached)


def report(missing, jobs, taken=(), left=None):
    """Prints how many of the missing ways have which reason; False if one that is proved impossible was taken."""
    reasons, wrong = why(missing, jobs, taken)
    print(f"{len(missing)} ways out of a branch that no run took, {len(missing) - len(reasons)} of them without a known reason:")
    for reason, count in collections.Counter(reasons.values()).most_common():
        print(f"  {count:4} {reason}")
    if left:
        left.write_text("".join(f"{a:x} {b:x}\n" for a, b in sorted(set(missing) - reasons.keys())))
    for a, b in wrong[:20]:
        print(f"  proved impossible, but taken: {a:06X} > {b:06X}")
    return not wrong


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("missing", type=Path)
    parser.add_argument("--open", type=Path)
    parser.add_argument("--jobs", type=int, default=9)
    args = parser.parse_args()
    report([tuple(int(part, 16) for part in line.split()) for line in args.missing.read_text().splitlines()], args.jobs, (), args.open)


if __name__ == "__main__":
    sys.exit(main())
