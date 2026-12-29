#!/usr/bin/env python3
"""Silent random-play survey: where does native play stop?

Every run cold-boots, picks a mission in the start menu and plays seeded, plausible pad input (mostly running right,
firing, jumping, throwing and aiming). The stops are tallied by handler, most frequent first, which ranks missing or
declining translations by how soon a player would meet them. A run that is still going proves only that nothing was
missing on its path; it is not compared with MAME. Inputs and final work RAM stay in build/play_survey/.

With `--area N`, the way out of the first N areas (byte 0x10C31D) is taken right away, so play begins in a later area, and
`--invincible` sets the game's own debug bit 7 of 0x10F000, so it lasts.

With `--starts`, every run begins from a recorded start state instead (the start_*.bin files of
capture_display_reference.py, or work RAM, three BIOS bytes, a zero and the display state), so the second half of a
mission is reached too; `--players 2` lets a second random player join.

  python tools/play_survey.py --missions 1 --seeds 45
  python tools/play_survey.py --missions 3 --area 2 --invincible --seeds 9
  python tools/play_survey.py --starts build/mission1_starts --periods 1200 --seeds 6 --players 2
"""
import argparse
import collections
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import random
import re
import subprocess
import time

from audit_recomp import ROOT

OUT = ROOT / "build/play_survey"
UP, DOWN, LEFT, RIGHT, A, B, C, D = 1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80
# Shares of turning back and standing still, and weights of aiming level / up / down.
AREA_PERIODS = 250   # between two ways out
STYLES = ((.12, .15, (6, 2, 1)), (.3, .5, (5, 1, 2)), (.5, .15, (5, 2, 2)), (.2, .2, (2, 1, 6)), (.2, .3, (2, 6, 1)))


def pad_script(mission, seed, periods, area=0, invincible=False):
    """`period:pad[:start]` events: credit and title, mission menu, soldier, then play from period 900 or from the area."""
    rng = random.Random(1000 * (mission - 1) + seed)
    events = ["90:0:1", "94:0:0"]
    for n in range(mission - 1):
        events += [f"{98 + n * 4}:{RIGHT:x}", f"{100 + n * 4}:0"]
    events += ["120:10", "124:0", "140:20", "144:0"]
    for n in range(seed % 4):
        events += [f"{350 + 10 * n}:{RIGHT:x}", f"{354 + 10 * n}:0"]
    events += ["390:10", "396:0"]
    period, retreat = 900, rng.uniform(0.05, 0.2)
    for _ in range(area):
        events.append(f"{period}:10c31d=ff")
        period += AREA_PERIODS
    if invincible:
        events.append(f"{period}:10f000=80")
    while period < periods - 40:
        roll = rng.random()
        move = LEFT if roll < retreat else 0 if roll < retreat + 0.15 else RIGHT
        aim = rng.choices((0, UP, DOWN), (6, 2, 1))[0]
        for _ in range(rng.randint(2, 9)):
            action = rng.choices((A, B, C, A | B, 0), (10, 3, 2, 2, 1))[0]
            start = 1 if rng.random() < 0.06 else 0
            events += [f"{period}:{move | aim | action:x}:{start}", f"{period + 5}:{move | aim:x}:0"]
            period += rng.randint(9, 14)
    return ",".join(events)


def random_pad(seed, periods):
    """{period: (pad, start)} of one player who plays from the second period on; every seventh one never shoots."""
    rng = random.Random(seed)
    back, still, aims = STYLES[seed % len(STYLES)]
    events, period = {}, 2
    while period < periods - 40:
        roll = rng.random()
        move = LEFT if roll < back else 0 if roll < back + still else RIGHT
        aim = rng.choices((0, UP, DOWN), aims)[0]
        for _ in range(rng.randint(2, 9)):
            action = rng.choices((A, B, C, A | B, D, 0), (0, 4, 1, 1, 1, 6) if seed % 7 == 3 else (10, 4, 2, 2, 1, 1))[0]
            events[period], events[period + 5] = (move | aim | action, rng.random() < 0.06), (move | aim, False)
            period += rng.randint(9, 14)
    return events


def start_script(seed, periods, players):
    """`period:pad:start:pad 2` events; a second player presses start right away and again when random play does."""
    one, two = random_pad(seed, periods), random_pad(seed + 5000, periods) if players == 2 else {}
    pads, events = [0, 0], []
    for period in sorted({*one, *two, *((3, 8) if players == 2 else ())}):
        starts = 0
        for player, moves in enumerate((one, two)):
            pads[player], pressed = moves.get(period, (pads[player], False))
            starts |= pressed << 2 * player
        if players == 2 and period == 3:
            starts |= 4
        events.append(f"{period}:{pads[0]:x}:{starts:x}:{pads[1]:x}")
    return ",".join(events)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--missions", type=int, nargs="+", default=[1], choices=range(1, 7))
    parser.add_argument("--area", type=int, nargs="+", default=[0], help="areas to begin in, counted from 0")
    parser.add_argument("--invincible", action="store_true")
    parser.add_argument("--starts", type=Path, help="play from every start_*.bin in this directory instead of a cold boot")
    parser.add_argument("--players", type=int, default=1, choices=(1, 2), help="with --starts")
    parser.add_argument("--seeds", type=int, default=45, help="runs per mission or start state")
    parser.add_argument("--first-seed", type=int, default=0)
    parser.add_argument("--periods", type=int, default=6000)
    parser.add_argument("--jobs", type=int, default=9)
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    starts = sorted(args.starts.glob("start_*.bin")) if args.starts else []
    if args.starts and not starts:
        raise SystemExit(f"FAIL: no start_*.bin in {args.starts}")

    def run(job):
        origin, area, seed = job
        name = f"{origin.stem}_p{args.players}_s{seed}" if starts else f"m{origin}" + (f"a{area}" if area else "") + f"_s{seed}"
        inputs = OUT / f"{name}.txt"
        inputs.write_text(start_script(seed, args.periods, args.players) if starts else
                          pad_script(origin, seed, args.periods, area, args.invincible))
        result = subprocess.run([ROOT / "build/Release/display_probe.exe", "play", ROOT / "ROM/extracted", origin if starts else "boot",
                                 str(args.periods), f"@{inputs}", OUT / f"{name}.rgb", OUT / f"{name}.ram"],
                                capture_output=True, text=True, timeout=180)
        (OUT / f"{name}.rgb").unlink(missing_ok=True)
        match = re.search(r"PERIODS (\d+) LOGIC_FRAMES \d+ (.*)", result.stdout)
        if not match:
            raise SystemExit(f"FAIL: {name}: {(result.stdout + result.stderr)[-300:]}")
        outcome = re.sub(r"\(actor \$[0-9A-F]+\) ", "", match[2].strip())
        if outcome != "RUNNING":
            stage = (OUT / f"{name}.ram").read_bytes()[0xC31E:0xC320]
            outcome += f", mission {int.from_bytes(stage, 'big') + 1}"
        return name, int(match[1]), outcome

    started = time.monotonic()
    jobs = [(mission, area, seed) for seed in range(args.first_seed, args.first_seed + args.seeds)
            for mission in starts or args.missions for area in ([0] if starts else args.area)]
    with ThreadPoolExecutor(args.jobs) as pool:
        results = list(pool.map(run, jobs))
    stops = collections.defaultdict(list)
    for name, periods, outcome in results:
        stops[outcome].append((periods, name))
    print(f"{len(results)} runs of {args.periods} periods in {time.monotonic() - started:.0f}s, "
          f"{len(stops.pop('RUNNING', []))} still running at the end")
    for outcome, runs in sorted(stops.items(), key=lambda item: -len(item[1])):
        print(f"{len(runs):4d}  {outcome}  (periods {min(runs)[0]} to {max(runs)[0]}, first {min(runs)[1]})")


if __name__ == "__main__":
    main()
