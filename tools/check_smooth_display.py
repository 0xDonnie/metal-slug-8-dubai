#!/usr/bin/env python3
"""Check the smooth display (include/mslug2/runtime/smooth_display.h) on real play of all six missions.

    python tools/check_smooth_display.py                    all missions side by side, about a minute
    python tools/check_smooth_display.py --missions 3 --frames 8000 --seed 7 --players 2
    python tools/check_smooth_display.py --wide             the same with the wide picture (docs/widescreen.md)

A machine player plays each mission twice at once: with the smooth display and without it. In every display period

  * work RAM, sound and the exact picture must be the same: the smooth display never touches the game;
  * the smooth picture without any movement must be the exact one, enlarged as well;
  * the picture that was worked out one period ahead must be the one that came, unless a button was pressed in that very period.

In every fourth period it also looks for gaps: places where a picture in between shows what is behind everything although the
exact picture shows nothing of it nearby. A few single pixels are normal, where two things move apart: on the train of Mission 3,
where four layers move at different speeds, every sixth picture has some. More than 12 pixels can be seen; the check fails if more
than GAPS of the pictures have that many. The title has a few: its letters and sparks fly over black. No MAME, no sound device, no
window.

With --wide the picture's middle must be the exact one, too, wherever the game's black columns do not cover it, and the report says
how often the scenery ended beside the picture. "View jumped" counts where the view did not slide there with the scenery: changes of
the scene. "Stretched": pictures for which there was less scenery than the window has room for.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import subprocess
import sys

from audit_recomp import ROOT

OUTPUT = ROOT / "build/smooth_display"
GAPS = 0.02


def play(tool, mission, players, frames, seed, wide):
    command = "wide" if wide else "smooth"
    script = OUTPUT / f"{command}_{mission}_seed_{seed}.txt"
    result = subprocess.run([str(tool), command, str(ROOT / "ROM/extracted"), str(mission), str(players), str(frames), str(seed), str(script)],
                            capture_output=True, text=True)
    text = result.stdout
    exact = result.returncode == 0 and "SMOOTH" in text
    gaps = re.search(r"GAPS (\d+) pixels in (\d+) of (\d+) pictures, more than 12 in (\d+)", text)
    share = int(gaps[4]) / max(int(gaps[3]), 1) if gaps else 1.0
    lines = [line for line in text.splitlines() if line.startswith(("SMOOTH", "COST", "SPRITES", "GAPS", "WIDE", "STOP")) or "differs" in line]
    good = exact and share <= GAPS
    return good, f"mission {mission}: {'ok' if good else 'FAIL'}, visible gaps in {share:.1%} of the pictures\n    " + "\n    ".join(lines + result.stderr.splitlines()[-3:])


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--missions", nargs="+", type=int, default=[1, 2, 3, 4, 5, 6])
    parser.add_argument("--frames", type=int, default=5000, help="logic frames per mission, 30 per second")
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--players", type=int, default=1, choices=(1, 2))
    parser.add_argument("--wide", action="store_true", help="the wide picture as well")
    parser.add_argument("--tool", type=Path, default=ROOT / "build/Release/play_scripts.exe")
    parser.add_argument("--jobs", type=int, default=6)
    args = parser.parse_args()
    OUTPUT.mkdir(parents=True, exist_ok=True)
    good = True
    with ThreadPoolExecutor(args.jobs) as pool:
        for ok, text in pool.map(lambda mission: play(args.tool, mission, args.players, args.frames, args.seed, args.wide), args.missions):
            print(text, flush=True)
            good = good and ok
    print("PASS" if good else "FAIL")
    return 0 if good else 1


if __name__ == "__main__":
    sys.exit(main())
