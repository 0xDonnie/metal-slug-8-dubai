#!/usr/bin/env python3
"""The program ROM as a graph: what can be reached from its entry points, and whether all of it is native.

Nodes are the 68000 instructions of P1 and of P2's second bank (seen at 0x200000), edges are what leads from one to the next:
the next instruction, branches, calls, jump tables, and every address that code or data names. Nothing is run. MAME's
disassembler (unidasm) decodes, the rest is worked out here, without the tool that drafted src/recomp/campaign_*.cpp.

  python tools/rom_graph.py            Compare the graph with the native code; list what it reaches and nobody translated.
  python tools/rom_graph.py --gaps     Also describe the bytes that look like code but that nothing reaches.
  python tools/rom_graph.py --why PC   One chain of edges from an entry point to this address.
  python tools/rom_graph.py --write-code-ranges   Write src/runtime/program_code.inc, with which mods.cpp tells code from data.
  python tools/rom_graph.py --sound    The same for the sound program (the Z80's M1), and which of its branches the recordings of
                                       tools/check_sound_driver.py took; --sound --missing lists the others.

Native means: inside a P1.code or P2.code span of tools/recomp_registry.jsonl, or in the body of a routine f_XXXXXX of
src/recomp/campaign_*.cpp. That says a translation exists, not that it is right: see tools/check_branches.py for that.
"""
import argparse
import collections
from concurrent.futures import ProcessPoolExecutor
import json
import os
from pathlib import Path
import pickle
import re
import struct
import subprocess

from audit_recomp import ROOT
from mission1_capture import DEFAULT_MAME

P1 = ROOT / "ROM/extracted/241-p1.be.bin"
P2 = ROOT / "ROM/extracted/241-p2.be.bin"
CODE_RANGES = ROOT / "src/runtime/program_code.inc"
CACHE = ROOT / "build/rom_graph/decoded.pkl"
BANK = 0x200000                     # P2's second megabyte; the first holds only graphics tables
LINE = re.compile(r"\s*([0-9a-f]+): ((?:[0-9a-f]{4} ?)+)\s+(.*)")
CONDITIONAL = re.compile(r"(b(hi|ls|cc|cs|ne|eq|vc|vs|pl|mi|ge|lt|gt|le)|db[a-z]+)(\.[bswl])?$")


class Rom:
    """The instruction at every even address, as (length, text)."""

    def __init__(self, mame):
        self.p1, self.p2 = P1.read_bytes(), P2.read_bytes()
        if CACHE.exists():
            self.decoded = pickle.loads(CACHE.read_bytes())
        else:
            unidasm = Path(mame).with_name("unidasm.exe" if Path(mame).suffix == ".exe" else "unidasm")
            parts = [(unidasm, image[start:start + PART + 8], base + start) for image, base in ((self.p1, 0), (self.p2[0x100000:], BANK))
                     for start in range(0, 0x100000, PART)]
            CACHE.parent.mkdir(parents=True, exist_ok=True)
            with ProcessPoolExecutor(min(8, os.cpu_count() or 1)) as pool:
                self.decoded = {address: found for part in pool.map(decode_part, parts) for address, found in part.items()}
            CACHE.write_bytes(pickle.dumps(self.decoded))

    def at(self, address):
        return self.decoded.get(address, (2, "dc.w    outside"))

    def long(self, address):
        if address < 0x100000 - 3:
            return struct.unpack_from(">I", self.p1, address)[0]
        if BANK <= address < BANK + 0x100000 - 3:
            return struct.unpack_from(">I", self.p2, address - BANK + 0x100000)[0]
        return None


PART, CELL = 0x20000, 20


def decode_part(part):
    """Decodes the instruction at each even address by itself: its ten bytes, then NOPs, one after the other in one file."""
    unidasm, code, base = part
    code += bytes(PART + 10 - len(code))
    path = CACHE.with_name(f"part_{base:06x}.bin")
    path.write_bytes(b"".join(code[at:at + 10] + b"\x4e\x71" * 5 for at in range(0, PART, 2)))
    out = subprocess.run([unidasm, path, "-arch", "m68000"], capture_output=True, text=True, check=True).stdout
    path.unlink()
    decoded = {}
    for line in out.splitlines():
        if (found := LINE.match(line)) and (cell := int(found[1], 16)) % CELL == 0:
            address = base + cell // CELL * 2
            text = found[3].strip()
            moved = address - cell          # the targets it prints belong to the place in the file
            if "; ($" in text:
                text = re.sub(r"; \(\$([0-9a-f]+)\)", lambda m: f"; (${(int(m[1], 16) + moved) & 0xFFFFFF:x})", text)
            elif text.split(" ")[0].split(".")[0] in ("bra", "bsr") or CONDITIONAL.match(text.split(" ")[0]):
                text = re.sub(r"\$([0-9a-f]+)$", lambda m: f"${(int(m[1], 16) + moved) & 0xFFFFFF:x}", text)
            decoded[address] = (len(found[2].split()) * 2, text)
    return decoded


def in_rom(address):
    return address % 2 == 0 and (0x400 <= address < 0x100000 or BANK <= address < BANK + 0x100000)


def flow(address, length, text):
    """(where the instruction can go on, its call, whether it jumps somewhere the text does not say)"""
    name, _, rest = text.partition(" ")
    base = name.split(".")[0]
    following = address + length
    shown = re.search(r"; \(\$([0-9a-f]+)\)", rest)
    target = int(shown[1], 16) if shown else None
    if target is None and (found := re.search(r"\$([0-9a-f]+)(\.[wl])?$", rest)) and "(" not in rest:
        target = int(found[1], 16)
    if base in ("rts", "rte", "rtr", "illegal", "dc", "reset", "stop") or base == "trap" and rest.strip() == "#$f":
        return [], None, False      # trap #$F (0x000ED4) stops the game with the system ROM's error screen; a message in text follows it
    if base in ("bra", "jmp"):
        return ([target], None, False) if target is not None else ([], None, True)
    if base in ("bsr", "jsr"):
        return [following], target, target is None
    if CONDITIONAL.match(name):
        return [following, target], None, False
    return [following], None, False


def indexed(address, text):
    """The start of the table that an instruction reaches with (displacement,PC,register)."""
    found = re.search(r"\((-?)\$([0-9a-f]+),PC,[AD]\d", text)
    return address + 2 + int(found[2], 16) * (-1 if found[1] else 1) if found else None


def named_addresses(address, text):
    """The addresses that an instruction names without going there."""
    name, _, rest = text.partition(" ")
    if name.split(".")[0] in ("bra", "jmp", "bsr", "jsr") or CONDITIONAL.match(name):
        return []
    found = [int(value, 16) for value in re.findall(r"; \(\$([0-9a-f]+)\)", rest)]
    if name in ("lea", "pea") or name.endswith(".l"):
        found += [int(value, 16) for value in re.findall(r"#\$([0-9a-f]+)", rest)]
    found += [int(value, 16) for value in re.findall(r"(?<![#(\w])\$([0-9a-f]+)\.l", rest)]
    if (table := indexed(address, text)) is not None:
        found.append(table)
    return found


class Graph:
    def __init__(self, rom):
        self.rom = rom
        self.code = {}          # instruction -> length
        self.came = {}          # instruction or data address -> (from where, how)
        self.unresolved = {}    # instructions that jump through a register
        self.data = set()
        self.likely = {}

    def looks_like_code(self, start):
        """From here to a return, nothing but instructions the game's compiler produces."""
        if start in self.code:
            return True
        if start not in self.likely:
            self.likely[start] = self._looks_like_code(start)
        return self.likely[start]

    def _looks_like_code(self, start):
        todo, seen, ends = [start], set(), 0
        while todo and len(seen) < 60:
            address = todo.pop()
            while address not in seen and address not in self.code:
                if not in_rom(address):
                    return False
                length, text = self.rom.at(address)
                name = text.split()[0]
                if name.startswith(("dc", "illegal", "ori.b", "reset", "stop", "chk", "trapv", "abcd", "sbcd", "movep", "tas", "rtr")) \
                        and not text.startswith("ori     #") or name in ("trap",) and "#$f" not in text:
                    return False
                seen.add(address)
                onwards, call, _ = flow(address, length, text)
                if call is not None and not (in_rom(call) or 0xC00000 <= call < 0xC20000):
                    return False
                if not onwards:
                    ends += 1
                    break
                todo += onwards[1:]
                address = onwards[0]
                if len(seen) >= 60:
                    break
            else:
                ends += 1
        return ends > 0 and (len(seen) > 1 or self.rom.at(start)[1].startswith(("rts", "jmp", "bra")))

    def walk(self, entry, source, how):
        todo = [(entry, source, how)]
        while todo:
            address, source, how = todo.pop()
            while address not in self.code:
                if not in_rom(address):
                    break
                length, text = self.rom.at(address)
                self.code[address] = length
                self.came.setdefault(address, (source, how))
                onwards, call, unknown = flow(address, length, text)
                if unknown:
                    self.unresolved[address] = text
                    todo += [(other, address, "jump table") for other in self.branches_at(indexed(address, text))]
                if call is not None and call not in self.code:
                    todo.append((call, address, "call"))
                for other in onwards[1:]:
                    todo.append((other, address, "branch"))
                for value in named_addresses(address, text):
                    if text.startswith("lea") and self.rom.at(value)[1].startswith(("bra", "bsr")):   # 0x0BB522: jsr (A0,D0.w)
                        todo += [(other, address, "jump table") for other in self.branches_at(value)]
                    yield value, address
                if not onwards:
                    break
                source, how, address = address, "next" if onwards[0] == address + length else "branch", onwards[0]

    def branches_at(self, table):
        """The entries of a jump table: branches of four bytes in a row, and what follows the last one."""
        entries = []
        while table is not None and in_rom(table):
            length, text = self.rom.at(table)
            if text == "nop":           # 0x07A916
                table += 2
                continue
            entries.append(table)
            if length != 4 or not text.startswith("bra"):
                break
            table += 4
        return entries

    def close(self, roots):
        """Everything the roots lead to. A named address is code if it looks like it; else it is data, and the addresses
        that stand in the data there, up to the next thing that is named, are followed as well."""
        todo = collections.deque(roots)
        pending = []
        while todo or pending:
            while todo:
                entry, source, how = todo.popleft()
                for value, at in self.walk(entry, source, how):
                    if in_rom(value) and value not in self.came:
                        if self.looks_like_code(value):
                            todo.append((value, at, "names"))
                        else:
                            self.came[value] = (at, "names data")
                            self.data.add(value)
                            pending.append(value)
            if pending:
                for value in pending:
                    self.scan(value, todo, pending)
                pending = []

    def scan(self, start, todo, pending):
        """Addresses in a table: longs from its start as long as they are addresses in the ROM."""
        at = start
        while (value := self.rom.long(at)) is not None and in_rom(value) and at not in self.code:
            if value not in self.came and value not in self.code:
                if self.looks_like_code(value):
                    todo.append((value, start, "table"))
                    self.came.setdefault(value, (start, "table"))
                else:
                    self.came[value] = (start, "table")
                    self.data.add(value)
                    pending.append(value)
            at += 4

    def why(self, address):
        chain, seen = [], set()
        while address in self.came and address not in seen:
            seen.add(address)
            source, how = self.came[address]
            chain.append((address, how))
            address = source
        return chain, address


def native(rom):
    """The bytes of P1 and P2's second bank that a translation claims, and the entries of the drafted routines."""
    claimed = {0: bytearray(0x100000), 1: bytearray(0x100000)}
    for line in (ROOT / "tools/recomp_registry.jsonl").read_text(encoding="utf-8").splitlines():
        entry = json.loads(line)
        kind = entry.get("kind")
        if kind in ("P1.code", "P2.code"):
            start = int(entry["offset"], 16) - (0x100000 if kind == "P2.code" else 0)
            if start >= 0:
                claimed[kind == "P2.code"][start:start + entry["bytes"]] = b"\1" * entry["bytes"]
    entries = set()
    for path in (ROOT / "src/recomp").glob("campaign_*.*"):
        text = path.read_text(encoding="utf-8")
        entries |= {int(value, 16) for value in re.findall(r"CampaignActor::f_([0-9A-F]{6})\(", text)}
        entries |= {int(value, 16) for value in re.findall(r"case 0x([0-9A-F]{4,6})U: \{", text)}      # a jump inside a routine
    return claimed, {value for value in entries if in_rom(value)}


def is_claimed(claimed, address):
    return claimed[address >= BANK][address & 0xFFFFF]


def dispatched():
    """Every address that the native dispatch knows by name: states, animation callbacks and stage hooks."""
    text = (ROOT / "src/recomp/campaign_dispatch.cpp").read_text(encoding="utf-8")
    found = {int(value, 16) for value in re.findall(r"case 0x([0-9A-F]+)U", text)}
    for line in (ROOT / "tools/recomp_registry.jsonl").read_text(encoding="utf-8").splitlines():
        entry = json.loads(line)
        if "handler" in entry:
            found.add(int(entry["handler"], 16))
    return {value for value in found if in_rom(value)}


# What an address in the ROM points at that is not native, and why.
EXPLAINED = {
    0x04E874: "a camera command's hook (spawns 0x072E86); nothing names the script at 0x04E77A that calls it",
    0x053B90: "the state 0x053B8A sets, in a routine at 0x053B64 that nothing names",
    0x0601F0: "tile numbers that decode as instructions",
    0x0D0026: "pairs of words in the tables at 0x0154D4 and elsewhere, not addresses",
}
# Data that decodes as instructions, named by the code before it.
DATA = {0x0013E2, 0x014432, 0x018704, 0x055ED2, 0x059EC4, 0x0870D2, 0x08F346, 0x094290}


def pointers(rom, inside):
    """Every long at an even address of P1 and of the half of P2 that holds scripts whose value is an address in the ROM, by
    value. `inside(address)`: P1 addresses to leave out, because the graph has read that instruction."""
    found = collections.defaultdict(list)
    for image, first, where in ((rom.p1, 0, 0), (rom.p2, 0x180000, BANK - 0x100000)):
        for start in (first, first + 2):
            size = (len(image) - start) // 4
            for index, value in enumerate(struct.unpack_from(f">{size}I", image, start)):
                if 0x2000 <= value < 0x300000 and not value & 1 and (value < 0x100000 or value >= BANK):
                    at = start + 4 * index
                    if where or not inside(at):
                        found[value].append(at + where)
    return found


def header_roots(rom):
    """The interrupt vectors and the four entries that the system ROM calls."""
    roots = [(value, 4 * i, f"vector {i}") for i in (25, 26, 27) if in_rom(value := rom.long(4 * i))]
    roots += [(at, 0x100, name) for at, name in ((0x122, "USER"), (0x128, "PLAYER_START"), (0x12E, "DEMO_END"), (0x134, "COIN_SOUND"))]
    return roots


def runs(addresses, lengths, slack=0):
    """Neighbouring instructions as (start, end)."""
    out = []
    for address in sorted(addresses):
        end = address + lengths[address]
        if out and address <= out[-1][1] + slack:
            out[-1][1] = max(end, out[-1][1])
        else:
            out.append([address, end])
    return out


def bodies(rom, entries):
    """The instructions of the drafted routines, each from its entry on, without what it calls or names."""
    drafted = Graph(rom)
    for entry in sorted(entries):
        for _ in drafted.walk(entry, 0, "routine"):
            pass
    return drafted


def whole(mame=DEFAULT_MAME):
    """The ROM and everything that can be reached: from the vectors, from the header, and through scripts."""
    rom = Rom(mame)
    graph = Graph(rom)
    for at in range(0x122, 0x13A, 6):   # the header's jumps lie below 0x400
        length, text = rom.at(at)
        graph.close([(target, at, "header") for target in flow(at, length, text)[0]])
    graph.close([root for root in header_roots(rom) if root[0] >= 0x400])
    graph.from_header = len(graph.code)
    graph.close([(entry, 0, "dispatch") for entry in sorted(dispatched() | native(rom)[1]) if entry not in graph.code])
    return rom, graph


M1 = ROOT / "ROM/extracted/241-m1.m1"
M1_CODE = 0x5800                    # behind it lie the songs, the effects and the instruments
# The jump tables: where they start, how many entries, bytes from one to the next, and whether an entry is an address or code.
M1_TABLES = ((0x2014, 16, 2, True), (0x2051, 16, 2, True), (0x4AB5, 4, 2, True), (0x4AD1, 4, 2, True), (0x4AED, 4, 2, True),
             (0x2621, 36, 4, False), (0x284F, 36, 4, False), (0x2A7D, 36, 4, False), (0x5385, 26, 3, False))
M1_RETURNS = (0x4ABD, 0x4AD9, 0x4AF5)   # pushed as return addresses in front of the jumps at 0x4AB4, 0x4AD0 and 0x4AEC


class SoundRom:
    """The Z80 instructions of the sound program that its three entries (reset, timer interrupt, command NMI) lead to."""

    def __init__(self, mame):
        self.m1 = M1.read_bytes()
        path = CACHE.with_name("m1.bin")
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(b"".join(self.m1[at:at + 4] + bytes(4) for at in range(M1_CODE)))
        unidasm = Path(mame).with_name("unidasm.exe" if Path(mame).suffix == ".exe" else "unidasm")
        out = subprocess.run([unidasm, path, "-arch", "z80"], capture_output=True, text=True, check=True).stdout
        self.decoded = {}
        for match in re.finditer(r"^\s*([0-9a-f]+): +((?:[0-9a-f]{2} )+) *(.*)$", out, re.MULTILINE):
            if int(match[1], 16) % 8 == 0:
                self.decoded[int(match[1], 16) // 8] = len(match[2].split()), " ".join(match[3].split())
        self.code, self.indirect = {}, []
        word = lambda at: self.m1[at] | self.m1[at + 1] << 8
        todo = [0x0000, 0x0038, 0x0066, *M1_RETURNS]
        for start, count, step, address in M1_TABLES:
            todo += [word(start + step * i) if address else start + step * i for i in range(count)]
        while todo:
            at = todo.pop()
            if at in self.code or at not in self.decoded:
                continue
            self.code[at], text = self.decoded[at]
            following, called = self.flow(at)
            todo += following + called
            if text.startswith("jp (") and not any(at < table[0] <= at + 1 for table in M1_TABLES):
                self.indirect.append(at)

    def flow(self, at):
        length, text = self.decoded[at]
        code, after = self.m1[at:at + length], at + length
        name, _, rest = text.partition(" ")
        near = after + (code[1] ^ 0x80) - 0x80 if name in ("jr", "djnz") else code[1] | code[2] << 8 if length == 3 else 0
        if name in ("jr", "djnz", "jp"):
            if rest.startswith("("):
                return [], []
            return ([after, near] if name == "djnz" or "," in rest else [near]), []
        if name == "call":
            return [after], [near]
        if name == "rst":
            return [after], [code[0] & 0x38]
        if name in ("ret", "reti", "retn"):
            return ([after] if rest else []), []
        return [after], []


def sound(mame, missing):
    rom = SoundRom(mame)
    claimed = bytearray(M1_CODE)
    for line in (ROOT / "tools/recomp_registry.jsonl").read_text(encoding="utf-8").splitlines():
        item = json.loads(line) if '"M1.code"' in line else None
        if item:
            claimed[int(item["offset"], 16):int(item["offset"], 16) + item["bytes"]] = b"\1" * item["bytes"]
    outside = [at for at in rom.code if not claimed[at]]
    print(f"{len(rom.code)} instructions of the sound program reached from reset, timer and command; {len(outside)} not in a registered translation")
    for start, end in runs(outside, rom.code):
        print(f"  NOT NATIVE  {start:04x}..{end:04x}  {rom.decoded[start][1]}")
    taken = {tuple(int(part, 16) for part in line.split(">")) for path in sorted((ROOT / "build/sound_reference").glob("*/edges.txt"))
             for line in path.read_text().split()}
    ways = []
    for at in rom.code:
        text = rom.decoded[at][1]
        following = rom.flow(at)[0]
        if len(following) == 2:
            ways += [(at, target) for target in following]
        elif text.startswith("ret "):
            ways += [(at, following[0]), (at, None)]
        elif text.startswith("call") and "," in text:
            ways += [(at, following[0]), (at, rom.flow(at)[1][0])]
    left = {source for source, target in taken if source in rom.code and target not in rom.flow(source)[0]}
    done = [way for way in ways if way in taken or way[1] is None and way[0] in left]
    print(f"branch outcomes taken in the recordings: {len(done)} of {len(ways)} ({len(done) / len(ways):.1%})")
    if missing:
        for at, target in sorted(set(ways) - set(done), key=lambda way: way[0]):
            print(f"  {at:04x}  {rom.decoded[at][1]:20} -> {'returns' if target is None else format(target, '04x')}")
    if outside or rom.indirect:
        raise SystemExit("FAIL: the sound program has code that is not native" if outside else f"FAIL: unknown jumps at {rom.indirect}")
    print("PASS")


def code_ranges(graph):
    """The instructions as {first, end} pairs, for src/runtime/mods.cpp."""
    ranges = []
    for address, length in sorted(graph.code.items()):
        if ranges and address <= ranges[-1][1]:
            ranges[-1][1] = max(ranges[-1][1], address + length)
        else:
            ranges.append([address, address + length])
    pairs = [f"{{0x{first:06X}U, 0x{end:06X}U}}," for first, end in ranges]
    lines = [" ".join(pairs[i:i + 5]) for i in range(0, len(pairs), 5)]
    return "// Where the program ROM holds 68000 code. Written by tools/rom_graph.py --write-code-ranges.\n" + "\n".join(lines) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--gaps", action="store_true")
    parser.add_argument("--write-code-ranges", action="store_true")
    parser.add_argument("--why", type=lambda value: int(value, 16))
    parser.add_argument("--sound", action="store_true")
    parser.add_argument("--missing", action="store_true")
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    args = parser.parse_args()
    if args.sound:
        return sound(args.mame, args.missing)
    rom, graph = whole(args.mame)
    if args.write_code_ranges:
        CODE_RANGES.write_text(code_ranges(graph), encoding="utf-8")
        return print(f"wrote {CODE_RANGES.relative_to(ROOT)}")
    if CODE_RANGES.read_text(encoding="utf-8") != code_ranges(graph):
        raise SystemExit(f"FAIL: {CODE_RANGES.relative_to(ROOT)} is out of date; run --write-code-ranges")
    claimed, entries = native(rom)
    drafted = bodies(rom, entries)

    failed = False
    missing = [a for a in graph.code if not is_claimed(claimed, a)]
    unregistered = [a for a in missing if a in drafted.code]
    untranslated = [run for run in runs([a for a in missing if a not in drafted.code], graph.code) if run[0] not in DATA]
    print(f"{graph.from_header} instructions reached from the vectors and the cartridge header, {len(graph.code)} with the states, "
          f"callbacks and hooks that only scripts name")
    print(f"{len(graph.unresolved)} jumps through a register or a table among them")
    print(f"{len(graph.code) - len(missing)} instructions in a registered translation; {len(unregistered)} more in drafted routines whose "
          f"registered span leaves them out, in {len(runs(unregistered, graph.code))} pieces")
    for start, end in untranslated:
        source, how = graph.came[start]
        print(f"  NOT NATIVE  {start:06x}..{end:06x}  {end - start:5} bytes  {how} from {source:06x}  {rom.at(start)[1][:44]}")
        failed = True

    covered = bytearray(0x400000)
    for address, length in graph.code.items():
        covered[address:address + length] = b"\1" * length
    for bank in (0, 1):
        for at, value in enumerate(claimed[bank]):
            if value:
                covered[bank * BANK + at] = 1
    named = pointers(rom, lambda at: covered[at] and covered[at + 2])
    spots = {}
    for value in sorted(named):
        if not covered[value] and graph.looks_like_code(value):
            group = next((start for start in EXPLAINED if start <= value < start + 0x140), None)
            if group is None:
                source = named[value][0]
                print(f"  NOT NATIVE  {value:06x}, named at {source:06x} and {len(named[value]) - 1} other places  {rom.at(value)[1][:44]}")
                failed = True
            else:
                spots[group] = spots.get(group, 0) + 1
    print(f"{len(named)} different addresses stand in the ROM's data; {len(spots)} places among them look like code and are not native, all known:")
    for start in sorted(spots):
        print(f"  {start:06x}  {EXPLAINED[start]}")
    if args.gaps:
        describe_gaps(rom, graph, covered)
    if args.why is not None:
        chain, origin = graph.why(args.why)
        for address, how in chain:
            print(f"{address:06x}  {how:10}  {rom.at(address)[1] if address in graph.code else 'data'}")
        print(f"{origin:06x}  origin")
    if failed:
        raise SystemExit("FAIL: the graph leads to code that is not native")
    print("PASS")


def describe_gaps(rom, graph, covered):
    """Pieces of code between the native routines: from after a return to the next return, with a call to native code in them."""
    dead, at, total = [], 0x400, 0
    while at < 0xF0000:
        if covered[at]:
            at += 2
            continue
        address, calls, good = at, 0, True
        while address < 0xF0000 and not covered[address]:
            length, text = rom.at(address)
            if text.startswith(("dc", "illegal", "ori.b")):
                good = False
                break
            _, call, _ = flow(address, length, text)
            calls += call is not None and call in graph.code
            address += length
            if text.startswith(("rts", "jmp", "bra")):
                break
        else:
            good = False
        if good and calls:
            dead.append((at, address))
            total += address - at
            at = address
        else:
            at += 2
    joined = []
    for start, end in dead:
        if joined and start - joined[-1][1] < 0x20:
            joined[-1][1] = end
        else:
            joined.append([start, end])
    print(f"{total} bytes look like code that calls native routines, in {len(joined)} places, and no address, branch or table leads there:")
    for start, end in joined:
        print(f"  {start:06x}..{end:06x}  {end - start:5} bytes  {rom.at(start)[1][:50]}")


if __name__ == "__main__":
    main()
