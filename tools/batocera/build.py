"""Builds build-linux/MSlug2 for Batocera (Linux, x86_64) on Windows, with Zig as the compiler:

    python tools/batocera/build.py [ZIG.EXE]

The program uses the SDL3 that Batocera 44 has, with its gamepad patches. Only its headers are needed here; a stand-in library with
the names of the functions takes its place for the linker. C++'s library is inside the program; the C library is Batocera's.
"""
import hashlib
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "build-linux"
ZIGS = [p / "strumenti/zig/ziglang/zig.exe" for p in (ROOT.parent, ROOT)]       # python -m pip install --target strumenti/zig ziglang==0.17.1
ZIG = Path(sys.argv[1]) if len(sys.argv) > 1 else next((p for p in ZIGS if p.is_file()), ZIGS[1])
HEADERS = next(p for p in (ROOT / "build/_deps/sdl3-src/include", ROOT.parent / "MS2EX/build/_deps/sdl3-src/include") if p.is_dir())
TARGET = ["-target", "x86_64-linux-gnu.2.36", "-mcpu=x86_64_v2"]
FLAGS = ["-std=c++20", "-O2", "-DNDEBUG", "-ffile-prefix-map=" + str(ROOT) + "=.", "-fno-sanitize=undefined", "-Wno-c++11-narrowing", "-w", "-I", str(ROOT / "include"), "-I", str(HEADERS)]


def run(*command):
    done = subprocess.run([str(c) for c in command], capture_output=True, text=True, encoding="utf-8", errors="replace", cwd=ROOT)
    if done.returncode:
        raise SystemExit(f"{' '.join(map(str, command))}\n{done.stderr[-6000:]}")
    return done.stderr


def sources():
    """What CMakeLists.txt puts into the game."""
    text = (ROOT / "CMakeLists.txt").read_text(encoding="utf-8")
    names = []
    for target in ("mslug2_recomp_core STATIC", "mslug2_video STATIC", "mslug2_audio STATIC", "mslug2_runtime STATIC"):
        names += re.search(re.escape(f"add_library({target}") + r"([^)]*)\)", text)[1].split()
    return names + re.search(r"add_executable\(MSlug2\s([^)]*)\)", text)[1].split()


def newest_header():
    """The state of all headers and included pieces, for deciding what to compile again."""
    sums = hashlib.sha256(" ".join(FLAGS + TARGET).encode())
    for folder in ("include", "src"):
        for path in sorted((ROOT / folder).rglob("*")):
            if path.is_file() and path.suffix != ".cpp":
                sums.update(path.as_posix().encode() + path.read_bytes())
    return sums.hexdigest()


def main():
    OUT.mkdir(exist_ok=True)
    shared = newest_header()

    def compile_one(name):
        target = OUT / (name.replace("/", "_") + ".o")
        mark = target.with_suffix(".sum")
        wanted = shared + hashlib.sha256((ROOT / name).read_bytes()).hexdigest()
        if not (target.exists() and mark.exists() and mark.read_text() == wanted):
            notes = run(ZIG, "c++", *TARGET, *FLAGS, "-c", ROOT / name, "-o", target)
            if notes.strip():
                print(name, notes[-1500:])
            mark.write_text(wanted)
        return target

    def attempt(name):
        try:
            return compile_one(name)
        except SystemExit as problem:
            return problem

    names = sources()
    with ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 2)) as pool:
        objects = list(pool.map(attempt, names))
    wrong = [o for o in objects if isinstance(o, SystemExit)]
    if wrong:
        raise SystemExit("\n\n".join(str(o) for o in wrong))
    used = set()
    for name in names:
        if "/sdl3/" in name:
            used |= set(re.findall(r"\b(SDL_[A-Za-z0-9]+)\s*\(", (ROOT / name).read_text(encoding="utf-8")))
    used |= set(re.findall(r"\b(SDL_(?:Destroy|Close)\w+)\b", (ROOT / "src/platform/sdl3/sdl_platform.h").read_text(encoding="utf-8")))
    used |= set(re.findall(r"\b(SDL_[A-Za-z0-9]+)\s*\(", "".join(p.read_text(encoding="utf-8") for p in (ROOT / "src/platform/sdl3").glob("*.h"))))
    exported = "".join(p.read_text(encoding="utf-8", errors="replace") for p in (HEADERS / "SDL3").glob("*.h"))
    used = sorted(n for n in used if re.search(r"SDLCALL\s+" + n + r"\s*\(", exported))
    (OUT / "standin.c").write_text("".join(f"void {name}(void) {{}}\n" for name in used))
    run(ZIG, "cc", *TARGET, "-shared", "-Wl,-soname,libSDL3.so.0", OUT / "standin.c", "-o", OUT / "libSDL3.so")
    run(ZIG, "c++", *TARGET, "-s", *objects, OUT / "libSDL3.so", "-lpthread", "-o", OUT / "MSlug2")
    data = (OUT / "MSlug2").read_bytes()
    print(f"{OUT / 'MSlug2'}: {len(data):,} bytes, {len(used)} SDL functions, SHA-256 {hashlib.sha256(data).hexdigest()}")


main()
