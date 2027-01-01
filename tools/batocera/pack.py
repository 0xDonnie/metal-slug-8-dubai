"""Makes the package for Batocera 44 (x86_64) from the game as it is now, one file for roms/ports:

    python tools/batocera/pack.py

Builds the Linux program (build.py), packs it with the ROM set, the mod and the logo, unpacks the result in WSL and plays it there:
the logos come up, and the same pressed keys lead to the same memory and picture as in the Windows program. Only then the file takes
its place in "pacchetti Batocera". The package holds the ROM set: it is for the owner's machine and not to be passed on.
"""
import hashlib
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PROJECT = ROOT.parent
MOD = "metal-slug-8-dubai"
SDL3 = next((p for p in (PROJECT / "strumenti/sdl3-prova", ROOT / "strumenti/sdl3-prova") if p.is_dir()), ROOT / "strumenti/sdl3-prova")
TARGET = PROJECT / "pacchetti Batocera" / "Metal Slug 8 Dubai.squashfs"
PERIODS = 5000      # display periods of a test game; its memory is compared 800 before the end, as the logos count apart


def linux(path):
    path = Path(path)
    return f"/mnt/{path.drive[0].lower()}{path.as_posix()[2:]}"


def wsl(*command, folder=ROOT, check=True):
    done = subprocess.run(["wsl", "-d", "Ubuntu", "--cd", linux(folder), "--exec", *map(str, command)], capture_output=True, text=True, errors="replace", timeout=400)
    if check and done.returncode:
        sys.exit(f"{command[0]}: {done.stdout[-1500:]}{done.stderr[-1500:]}")
    return done


def fill(inside):
    (inside / "ROM").mkdir(parents=True)
    shutil.copy2(ROOT / "build-linux/MSlug2", inside / "MSlug2")
    shutil.copy2(ROOT / "tools/dubai/logo-0xdonnie.png", inside / "logo.png")
    for name in ("mslug2.zip", "neogeo.zip"):
        if (ROOT / "ROM" / name).exists():
            shutil.copy2(ROOT / "ROM" / name, inside / "ROM" / name)
    shutil.copytree(ROOT / "mods" / MOD, inside / "mods" / MOD)
    (inside / "run.sh").write_bytes((ROOT / "tools/batocera/run.sh").read_bytes().replace(b"\r\n", b"\n"))


JOBS = [("logo", ["--periods", 130]), ("snk", ["--periods", 690]), ("titolo", ["--periods", 760])]
JOBS += [(f"partita-{s}", ["--random-pads", s, "--periods", PERIODS, "--capture-at", PERIODS - 800]) for s in (1, 2, 3)]
COMMON = ["--unpaced", "--silent", "--no-save", "--screenshot", "s.bmp"]


UNPACKED = "/var/tmp/metal-slug-8-dubai-prova"


def linux_step(text, folder, name):
    script = folder / f"{name}.sh"
    script.write_bytes((text + "\n").encode())
    try:
        return wsl("bash", linux(script), check=False)
    except subprocess.TimeoutExpired:
        return subprocess.CompletedProcess(name, 1, "", "WSL non risponde")


def on_linux(package, folder):
    """Unpacks the package in WSL and plays it there, one game after the other, as WSL may have little memory. WSL itself stops now and
    then: each step is a call of its own, and only the one that was cut is done again."""
    was_running = "Ubuntu" in subprocess.run(["wsl", "-l", "--running", "-q"], capture_output=True).stdout.decode("utf-16-le", "replace")
    steps = [("apri", f"rm -rf '{UNPACKED}' && unsquashfs -quiet -no-progress -d '{UNPACKED}' '{linux(package)}' && sync && echo 'codice 0'")]
    for name, options in JOBS:
        at = linux(folder / name)
        # As on Batocera: run.sh looks for the players' devices in the command line of the program that started it.
        steps.append((name, f"export SDL_VIDEO_DRIVER=dummy LD_LIBRARY_PATH='{linux(SDL3)}' MSLUG_SAVES='{at}'\n"
                      f"bash -c 'bash \"$1/run.sh\" \"${{@:4}}\"; exit $?' launch '{UNPACKED}' -p1devicepath /dev/input/event91 "
                      + " ".join(map(str, COMMON + options)) + " 2>&1\necho \"codice $?\""))
    try:
        for name, text in steps:
            for attempt in range(1, 7):
                done = linux_step(text, folder, name)
                if "codice" in done.stdout:
                    break
                print(f"   WSL si e' fermato ({name}, tentativo {attempt})", flush=True)
                if not was_running:
                    subprocess.run(["wsl", "--terminate", "Ubuntu"], capture_output=True)
                time.sleep(5 * attempt)
            else:
                sys.exit("WSL si ferma sempre, riprova piu' tardi: " + (done.stdout + done.stderr)[-800:])
            if name != "apri":
                (folder / name / "out.txt").write_text(done.stdout, encoding="utf-8")
    finally:
        wsl("rm", "-rf", UNPACKED, check=False)
        if not was_running:
            subprocess.run(["wsl", "--terminate", "Ubuntu"], capture_output=True)


def on_windows(folder, name, options):
    game = json.loads((ROOT / "build/launch/Release/current.json").read_text())["executable"]
    return subprocess.run([game, "--roms", str(ROOT / "ROM/mslug2.zip"), "--mods-dir", str(ROOT / "mods"), "--mods", MOD, "--missions",
                           "--logo", str(ROOT / "tools/dubai/logo-0xdonnie.png"), *map(str, COMMON + options)], cwd=folder / name, capture_output=True,
                          env=dict(os.environ, SDL_VIDEO_DRIVER="dummy"), timeout=300).returncode


def compare(folder, package):
    for side in ("linux", "windows"):
        for name, _ in JOBS:
            (folder / side / name / "build").mkdir(parents=True)
    with ThreadPoolExecutor(3) as pool:
        theirs = [pool.submit(on_windows, folder / "windows", *job) for job in JOBS]
        on_linux(package, folder / "linux")
    for (name, _), code in zip(JOBS, theirs):
        said = (folder / "linux" / name / "out.txt").read_text(errors="replace")
        if "codice 0" not in said or "without a stop" not in said or code.result() != 0:
            sys.exit(f"La prova {name} non e' riuscita:\n{said[-1500:]}")
        if "players: /dev/input/event91," not in said:
            sys.exit("run.sh non trova i comandi dei giocatori:\n" + said)
        for file in ["s.bmp"] + (["build/native_capture_ram.bin", "build/native_capture_vram.bin"] if name.startswith("partita") else []):
            if (folder / "linux" / name / file).read_bytes() != (folder / "windows" / name / file).read_bytes():
                sys.exit(f"{name}: la versione Linux non fa lo stesso di quella Windows ({file})")
        print(f"   {name}: uguale alla versione Windows")


def main():
    print("1. Programma per Linux", flush=True)
    if subprocess.run([sys.executable, str(ROOT / "tools/batocera/build.py")]).returncode:
        sys.exit(1)
    TARGET.parent.mkdir(exist_ok=True)
    fresh = TARGET.with_name("in-prova.squashfs")
    with tempfile.TemporaryDirectory(dir=ROOT / "build") as folder:
        folder = Path(folder)
        print("2. Pacchetto", flush=True)
        fill(folder / "package")
        fresh.unlink(missing_ok=True)
        wsl("mksquashfs", linux(folder / "package"), linux(fresh), "-comp", "gzip", "-all-root", "-no-xattrs", "-noappend", "-quiet", "-no-progress")
        print("3. Prova del pacchetto, riaperto in Linux", flush=True)
        compare(folder / "prove", fresh)
    fresh.replace(TARGET)
    data = TARGET.read_bytes()
    print(f"\nFatto: {TARGET}\n{len(data) / 1e6:.0f} MB, SHA-256 {hashlib.sha256(data).hexdigest()}\nVa copiato su Batocera in roms/ports.")


main()
