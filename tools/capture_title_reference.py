"""Capture the MVS single-coin title countdown silently in a disposable directory."""
import argparse
from pathlib import Path
import subprocess
import tempfile

from mission1_capture import ROOT, DEFAULT_MAME, DEFAULT_ROMS, check_roms
from reference_environment import clean_reference_environment


def capture(mame, roms, start, tutorial=False):
    base = ROOT / "build" / "title_reference"
    base.mkdir(parents=True, exist_ok=True)
    check_roms(roms)
    out = Path(tempfile.mkdtemp(dir=base))
    cmd = [str(mame), "mslug2", "-noreadconfig", "-rompath", str(roms),
           "-nonvram_save", "-noautosave", "-sound", "none", "-video", "none",
           "-nothrottle", "-skip_gameinfo", "-autoboot_delay", "0",
           "-autoboot_script", str(ROOT / "tools" / "reference_title.lua"),
           "-seconds_to_run", "110" if tutorial else "65"]
    for option, folder in (("cfg_directory", "cfg"), ("nvram_directory", "nvram"),
                           ("state_directory", "states"), ("homepath", "home"), ("snapshot_directory", "snapshots")):
        (out / folder).mkdir()
        cmd.extend(["-" + option, str(out / folder)])
    env = clean_reference_environment()
    env["MSLUG_TITLE_DIR"] = out.as_posix()
    env["MSLUG_TITLE_START"] = "1" if start or tutorial else "0"
    env["MSLUG_TUTORIAL"] = "1" if tutorial else "0"
    print(out, flush=True)
    with (out / "mame.log").open("w") as log:
        subprocess.run(cmd, env=env, cwd=out, stdout=log, stderr=subprocess.STDOUT, check=True, timeout=120)
    if "TITLE_CAPTURE_DONE" not in (out / "mame.log").read_text(errors="replace"):
        raise RuntimeError(f"Title capture incomplete, see {out / 'mame.log'}")
    for name in ("title.rgb", "blank.rgb"):
        if (out / name).stat().st_size != 320 * 224 * 3:
            raise RuntimeError(f"Incomplete {name} at TIME 08")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--roms", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--start", action="store_true", help="Press 1P Start at TIME 08 instead of waiting for timeout")
    parser.add_argument("--tutorial", action="store_true", help="Trace the instruction actors after Start")
    args = parser.parse_args()
    capture(args.mame.resolve(), args.roms.resolve(), args.start, args.tutorial)
