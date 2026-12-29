#!/usr/bin/env python3
"""Check the mod layer with the real ROM set, silently.

  * every mod under mods/ loads without a message;
  * the pictures that `mod_tool.py look` makes of a moment, given back unchanged, change nothing at all;
  * the same pictures with their colour numbers turned round, together with palettes turned round the other way, show the
    same screen: every sprite, tile and palette of it has then gone through the PNG reader and into the right place;
  * every sound and song of the cartridge, replaced by silence, leaves nothing to be heard, and replaced by a tone, the tone;
  * mods with mistakes are refused with a message that names the line, and leave nothing behind.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import zlib

import mod_tool

ROOT = mod_tool.ROOT
WORK = ROOT / "build/check_mods"
MISSION = "60:0:10,66:0:0,120:0:1,126:0:0,200:10:0,206:0:0,1000:20,1006:0,1400:10,1406:0"
# name: script, period
MOMENTS = {"title": ("60:0:10,66:0:0", 110), "tutorial": (MISSION, 900), "soldiers": (MISSION, 1220),
           "mission": (MISSION + ",2100:18,2140:8,2300:18,2330:8,2400:10,2404:8", 2500)}


# Colours that are alike can only be told apart by their number in the PNG's palette. That matters where one palette fades into
# another, in which they are not alike.
WITHOUT_FADES = {"title", "tutorial"}


def probe(mods, *arguments):
    return subprocess.run([str(mod_tool.PROBE), *map(str, arguments)], capture_output=True, text=True,
                          env={**os.environ, "MSLUG_MODS": str(mods)})


def play(mods, names, script, period, folder):
    folder.mkdir(parents=True, exist_ok=True)
    files = [folder / name for name in ("picture.rgb", "ram.bin", "vram.bin")]
    entry = f"0:mods={names}," if names else ""
    result = probe(mods, "play", mod_tool.ROMS, "boot", period, entry + script, *files)
    if result.returncode or " STOP " in result.stdout:
        raise SystemExit(f"FAIL: {folder.name}: {(result.stdout + result.stderr).strip()}")
    return [file.read_bytes() for file in files]


def write_mod(name, lines):
    folder = WORK / "mods" / name
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "mod.txt").write_text("\n".join(lines) + "\n")
    return folder


def write_filtered(path, width, height, pixels, palette):
    """As a paint program writes it: 32 bits a pixel, every line with another of PNG's filters."""
    def chunk(kind, data):
        return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    colours = [bytes(rgb) + (b"\xff" if index else b"\0") for index, rgb in enumerate(palette)]
    rows, above, stride = [], bytes(width * 4), width * 4
    for y in range(height):
        line = b"".join(colours[index] for index in pixels[y * width:(y + 1) * width])
        kind, out = y % 5, bytearray(stride)
        for i in range(stride):
            a, b, c = line[i - 4] if i >= 4 else 0, above[i], above[i - 4] if i >= 4 else 0
            p = a + b - c
            paeth = min((abs(p - a), 0, a), (abs(p - b), 1, b), (abs(p - c), 2, c))[2]
            out[i] = line[i] - (0, a, b, (a + b) // 2, paeth)[kind] & 255
        rows.append(bytes([kind]) + out)
        above = line
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
                     + chunk(b"IDAT", zlib.compress(b"".join(rows), 6)) + chunk(b"IEND", b""))


def turned_round(index):
    return (index + 6) % 15 + 1 if index else 0


def pictures(moment):
    script, period = MOMENTS[moment]
    rom = mod_tool.Rom()
    original = play(WORK / "mods", "", script, period, WORK / moment)
    sprites, tiles, letters = mod_tool.on_screen(rom, original[1], original[2])
    same, turned = [], []
    palettes = set()
    folders = [WORK / "mods" / f"{moment}-{kind}" for kind in ("same", "turned")]
    for folder in folders:
        folder.mkdir(parents=True, exist_ok=True)

    def add(line, name, picture, palette):
        width, height, pixels = picture
        if not width:
            return
        colours = rom.palette(palette)
        mod_tool.write_png(folders[0] / name, width, height, pixels, colours)
        turned_colours = [mod_tool.MAGENTA] + [None] * 15
        for index in range(1, 16):
            turned_colours[turned_round(index)] = colours[index]
        write = write_filtered if moment in WITHOUT_FADES else mod_tool.write_png
        write(folders[1] / name, width, height, [turned_round(index) for index in pixels], turned_colours)
        same.append(f'{line} palette 0x{palette:X} = "{name}"')
        turned.append(same[-1])
        if palette not in palettes:
            palettes.add(palette)
            turned.append(f"palette 0x{palette:X} = " + ", ".join("#%02X%02X%02X" % rgb for rgb in turned_colours[1:]))

    for address, palette in sorted(sprites):
        add(f"sprite 0x{address:06X}", f"s_{address:06X}_{palette:03X}.png", rom.sprite(address), palette)
    for palette, codes in sorted(tiles.items()):
        add(f"tiles {mod_tool.ranges(codes)}", f"t_{codes[0]:05X}_{palette:03X}.png", mod_tool.sheet([rom.tile(code) for code in codes], 16, 16), palette)
    for palette, codes in sorted(letters.items()):
        add(f"fix {mod_tool.ranges(codes)}", f"f_{codes[0]:03X}_{palette:03X}.png", mod_tool.sheet([rom.fix_tile(code) for code in codes], 32, 8), palette)
    write_mod(f"{moment}-same", same)
    write_mod(f"{moment}-turned", turned)
    with ThreadPoolExecutor() as pool:
        unchanged, other = pool.map(lambda kind: play(WORK / "mods", f"{moment}-{kind}", script, period, WORK / f"{moment}_{kind}"), ("same", "turned"))
    count = sum(unchanged[0][i:i + 3] != original[0][i:i + 3] for i in range(0, len(original[0]), 3))
    wrong = sum(other[0][i:i + 3] != original[0][i:i + 3] for i in range(0, len(original[0]), 3))
    good = unchanged == original and other[0] == original[0] and other[2] == original[2]
    print(f"{'PASS' if good else 'FAIL'} {moment}: {len(sprites)} sprites, {sum(map(len, tiles.values()))} tiles and {sum(map(len, letters.values()))} letters with {len(palettes)} palettes; "
          f"given back unchanged {count} pixels differ, turned round {wrong}")
    return good


BAD = {
    "no-such-word": "colour 5 = 3", "too-big": "byte 0x92468 = 300", "in-ram": "word 0x10C34C = 5", "outside": "long 0x2FFFFE = 1",
    "wrong-was": "word 0x092468 was 31 = 60", "long-text": 'text 0x098E62 was "INSERT COIN" = "INSERT COINS"', "no-file": 'sprite 0x100000 = "none.png"',
    "no-sprite": 'sprite 0x100002 palette 1 = "none.png"', "bad-colour": "palette 3 = #12345", "bad-rule": "frame: p1_ammo = (3 + ",
    "unknown-name": "frame: ammo = 3", "outside-folder": 'sprite 0x100000 = "../other/a.png"', "song": 'sound 0x20 = "a.wav"',
}


def mistakes():
    good = True
    for name, line in BAD.items():
        write_mod(f"bad-{name}", ["name = bad", "word 0x092468 was 30 = 99", line])
        # The good mod after it checks with `was` that the first change was taken back.
        write_mod("after", ["word 0x092468 was 30 = 60"])
        result = probe(WORK / "mods", "mods", mod_tool.ROMS, WORK / "mods", f"bad-{name}+after")
        fine = result.returncode != 0 and f"bad-{name}/mod.txt, line 3: " in result.stdout and "OK after" in result.stdout and "OK bad" not in result.stdout
        good = good and fine
        if not fine:
            print(f"FAIL {name}: {result.stdout.strip()}")
    print(f"{'PASS' if good else 'FAIL'} mistakes: {len(BAD)} mods with one are refused and leave nothing behind")
    return good


def sounds(parts=8):
    tool = mod_tool.PROBE.with_name("sound_probe" + mod_tool.PROBE.suffix)
    with ThreadPoolExecutor(parts) as pool:
        results = list(pool.map(lambda part: subprocess.run([str(tool), "replaced", str(mod_tool.ROMS), str(part), str(parts)],
                                                            capture_output=True, text=True), range(parts)))
    count = sum(int(result.stdout.split("SOUNDS ")[1].split()[0]) for result in results)
    good = count > 250 and not any(result.returncode for result in results)
    print(f"{'PASS' if good else 'FAIL'} sounds: {count} replaced ones are heard alone, at their volume and pitch")
    for result in results:
        print("".join(f"  {line}\n" for line in result.stdout.splitlines() if line.startswith("WRONG")), end="")
    return good


def examples():
    names = sorted(path.parent.name for path in (ROOT / "mods").glob("*/mod.txt"))
    result = probe(ROOT / "mods", "mods", mod_tool.ROMS, ROOT / "mods", "+".join(names))
    messages = [line for line in result.stdout.splitlines() if not line.startswith(("OK ", "RULES "))]
    good = result.returncode == 0 and not messages and len(names) > 0
    print(f"{'PASS' if good else 'FAIL'} examples: {', '.join(names)}" + "".join("\n  " + line for line in messages))
    return good


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.parse_args()
    if WORK.exists():
        shutil.rmtree(WORK)     # made by this script alone
    with ThreadPoolExecutor(4) as pool:
        jobs = [pool.submit(examples), pool.submit(mistakes), pool.submit(sounds), *(pool.submit(pictures, moment) for moment in MOMENTS)]
    if not all([job.result() for job in jobs]):
        raise SystemExit(1)


if __name__ == "__main__":
    main()
