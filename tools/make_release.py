#!/usr/bin/env python3
"""Packs the Windows download: build/release/MS2EX-<version>-windows-x64.zip and its SHA-256.

    python tools/dev.py build
    python tools/make_release.py

It holds the program, SDL3, the licenses, the example mods and an empty ROM folder with a note. Nothing of the game: every file is
compared with the chips of the ROM set before it goes in.
"""

from __future__ import annotations

import hashlib
import re
import sys
import zipfile
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PAGE = "https://github.com/Andreas711/MS2EX"
ROM_CRCS = {0x2A53C5DA, 0x38883F44, 0xF3D32F0F, 0x394B5E0D, 0xE5806221, 0x9F6BFA6F, 0x7D3E306F, 0x94520EBD, 0x99EC20E8, 0xECB16799, 0xC2EA0CFD}
LARGEST = 16 << 20      # bytes; the ROM set is larger

README = f"""MS2EX {{version}}
Metal Slug 2, rebuilt in C++ from the arcade game's own program.
{PAGE}


START
-----
1. Unpack this whole ZIP file into a folder of its own.
2. Put your mslug2.zip (NGM-2410) into the folder ROM. Do not unpack it.
   The game itself is not part of this download.
3. Start MSlug2.exe.

The program is not signed, so Windows may ask before it starts it for the
first time. You can also build it yourself: see the page above.


KEYS
----
Arrows  move and aim            5      insert a coin
Z       shoot                   Enter  start
X       jump                    F2     choose a mission
C       throw a grenade         Escape quit

F3  slowdown off and on         F8   play online
F4  mods                        F9   wide picture
F5  start again                 F11  full screen
F7  smooth movement             M    sound off and on

Gamepads work, too: Back inserts a coin, Start starts.
High scores and your choices are kept in the folder save.

All options, mods and online play: {PAGE}#readme


LICENSES
--------
MS2EX: MIT, see LICENSE.txt. SDL3: zlib, see SDL3-LICENSE.txt.
MS2EX is a fan project. It is not made, supported or approved by SNK.
Metal Slug and Neo Geo are trademarks of SNK CORPORATION.
"""

ROM_NOTE = """Put your mslug2.zip (Metal Slug 2, NGM-2410) into this folder. Do not unpack it.

If you have a neogeo.zip, it can go here as well. Only the hardware test at
the start uses it, for the text that the arcade board leaves on the screen.
"""


def windows_text(text: str) -> bytes:
    return text.replace("\r\n", "\n").replace("\n", "\r\n").encode("utf-8")


def main() -> int:
    found = re.search(r"^\s*VERSION\s+(\d+\.\d+\.\d+)", (ROOT / "CMakeLists.txt").read_text(encoding="utf-8"), re.MULTILINE)
    if not found:
        sys.exit("no version in CMakeLists.txt")
    version = found.group(1)
    programs = ROOT / "build" / "Release"
    files = {
        "MSlug2.exe": (programs / "MSlug2.exe").read_bytes(),
        "SDL3.dll": (programs / "SDL3.dll").read_bytes(),
        "README.txt": windows_text(README.format(version=version)),
        "LICENSE.txt": windows_text((ROOT / "LICENSE").read_text(encoding="utf-8")),
        "SDL3-LICENSE.txt": windows_text((ROOT / "build/_deps/sdl3-src/LICENSE.txt").read_text(encoding="utf-8")),
        "ROM/put mslug2.zip here.txt": windows_text(ROM_NOTE),
    }
    for mod in sorted((ROOT / "mods").glob("*/mod.txt")):
        files[mod.relative_to(ROOT).as_posix()] = windows_text(mod.read_text(encoding="utf-8"))
    for name, data in files.items():
        if zlib.crc32(data) in ROM_CRCS or len(data) > LARGEST or name.endswith(".zip"):
            sys.exit(f"{name} must not be passed on")
        if name.endswith((".exe", ".dll")) and re.search(rb"(?i)(vcruntime|msvcp|ucrtbase|api-ms-win-crt)[\w.-]*\.dll", data):
            sys.exit(f"{name} needs a Visual C++ runtime that a player may not have")
        if re.search(rb"(?i)[a-z]:[\\/]+users[\\/]", data) or str(ROOT).encode() in data:
            sys.exit(f"{name} names folders of this computer")
    target = ROOT / "build" / "release" / f"MS2EX-{version}-windows-x64.zip"
    target.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(target, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as archive:
        for name, data in files.items():
            info = zipfile.ZipInfo(f"MS2EX/{name}", (1998, 2, 23, 0, 0, 0))
            info.compress_type = zipfile.ZIP_DEFLATED
            archive.writestr(info, data)
            print(f"{len(data):>10,} {name}")
    print(f"{target}\n{target.stat().st_size:,} bytes, SHA-256 {hashlib.sha256(target.read_bytes()).hexdigest()}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
