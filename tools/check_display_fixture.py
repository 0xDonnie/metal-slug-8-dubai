"""Run the existing display comparisons in scratch space, preserving the entire capture."""
import argparse
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

from dev_workspace import ROOT, STATE


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("capture", type=Path)
    parser.add_argument("--probe", type=Path, required=True)
    parser.add_argument("--periods", type=int, required=True)
    args = parser.parse_args()
    capture = args.capture.resolve()
    labels = (capture / "frames.txt").read_text(encoding="utf-8").splitlines()
    chain = labels[0].startswith("boundary ")
    frames = {int(line.split()[0]) for line in labels[int(chain):] if line.strip()}
    pixels = {int(p.stem.split("_")[1]) for p in capture.glob("pixels_*.bin")}
    if len(frames) != args.periods or frames != pixels:
        raise FileNotFoundError(f"Expected {args.periods} periods for {capture.name}, "
                                f"found {len(frames)} labels and {len(pixels)} pictures")
    STATE.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="display-", dir=STATE) as scratch:
        work = Path(scratch) / capture.name
        work.mkdir()
        for file in capture.iterdir():
            if re.fullmatch(r"(?:pixels|state|start|ram)_\d+\.bin|events_\d+\.txt|frames\.txt|mame\.log", file.name):
                shutil.copyfile(file, work / file.name)
        for frame in frames:
            for name in (f"state_{frame}.bin", f"events_{frame}.txt"):
                if not (work / name).is_file():
                    raise FileNotFoundError(capture / name)
        checks = ["check_display_renderer.py"]
        if chain:
            for name in ("mame.log", f"start_{labels[0].split()[1]}.bin"):
                if not (work / name).is_file():
                    raise FileNotFoundError(capture / name)
            checks.append("check_native_display.py")
        failed = False
        for check in checks:
            result = subprocess.run([sys.executable, ROOT / "tools" / check, work, "--probe", args.probe])
            failed |= result.returncode != 0
        return int(failed)


if __name__ == "__main__":
    sys.exit(main())
