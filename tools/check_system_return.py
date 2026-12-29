#!/usr/bin/env python3
"""Compare the native return to the system ROM, the logo, coins and the restart with MAME.

Takes captures made with `tools/capture_system_return.py` (see CASES). Native play starts from the capture's last root
wait before the event and gets the capture's coins and buttons. Compared:
  * every picture from the event to the first root wait of the restarted game, pixel by pixel;
  * VRAM during the logo, except MAME's own sprite lists;
  * complete work RAM at that first root wait, and after every native logic frame that follows, against the original's
    root waits in the same order. The stack, the system ROM's private bytes and the terrain solver's dead scratch are
    left out, and so are the clocks that count display periods: the original needs more periods per logic frame. The
    first root wait also leaves out 0x10C247 ("palettes to copy"): the original's VBlank can land on either side of the
    last palette write there, and the captures show both values.
The original drops below 30 frames a second in the attract sequence's crowded scenes, whose particles then move further
per frame. Native play keeps two periods per logic frame (docs/runtime-plan.md, "Timing finding"), so a case ends, with a
note, at the first difference in a frame that took the original longer.
  * the system ROM's variables (request, mode, title clock, credits, Start answers) after every period of the sessions in
    SESSIONS, which insert coins and press Start on the title, in play, with too few credits and not at all;
  * complete work RAM and VRAM at every root wait of the scenes in SCENES. The original's logic may end before or after a
    VBlank, or run over it, so each byte must equal the native one before or after that VBlank; nothing else runs between
    the two. A frame that did not take the original two periods is played on its own from the state before it, and only
    its work RAM is compared: the system ROM's button, Start and coin bytes before or after the same VBlank, the rest after
    the same logic frame, whose buttons may come from the VBlank after the first. The sound queue's read position, which
    moves once per period, is left out. A frame whose wait was over before it began is not compared: play continues from the
    original's state there.
The captures are made on demand under build/system_return/ and must not be committed.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import random
import shutil
import subprocess
import sys
import tempfile

from audit_recomp import ROOT
from check_terrain_entry import DEAD_SCRATCH

CAPTURES = ROOT / "build/system_return"
DAMAGED_CARD = CAPTURES / "damaged.neo"
GAME = "1310:start1:6,1700:a:6,2200:right:30000"
STACK = range(0xF010, 0xF300)
# Private to the system ROM: its counters and scratch, and the input block's status bytes.
SYSTEM_PRIVATE = set(range(0xF300, 0xFD80)) | set(range(0xFDBE, 0xFDDA)) | set(range(0xFEE0, 0xFEE8)) | {0xFEDC, 0xFEDD} | {0xFD81, 0xFEC4, 0xFEC7, 0xFEC8, 0xFEC9} | set(range(0xFE80, 0xFE90)) | set(range(0xFF00, 0x10000))
SPRITE_LISTS = range(0x8600, 0x8700)
PIXELS, VRAM_WORDS, PALETTE_WORDS = 320 * 224, 0x8800, 0x1000
# Counted per display period: the VBlank counters, the input block's repeat timers and the title clock.
PERIOD_CLOCKS = {0x008A, 0x008B, 0xFDDA, 0xFDDB} | {base + n for base in (0xFD94, 0xFD9A, 0xFEE8, 0xFEEE) for n in (4, 5)}
LONGEST_FRAME = 60  # periods between root waits; after a longer gap the system ROM was in charge
# Written by the system ROM in every VBlank: the last button samples, Start, the Start request and the coin latch. In a frame
# that took the original longer they are compared before or after the same VBlank, not after the same logic frame.
VBLANK_SAMPLES = {0xF002, 0xFDAC, 0xFDAD, 0xFDB4} | {base + n for base in (0xFD94, 0xFD9A, 0xFEE8, 0xFEEE) for n in (1, 2, 3)}
SOUND_READ = 0x5AF9     # the sound queue's read position also moves with every display period
# A game that ends soon: the player falls again and again until no life is left; then a high score is entered.
SHORT_GAME = "1200:coin1:6,1300:start1:6,1700:start1:6,1900:a:6,2400:a:6,2600:a:6"
ONE_LIFE = ",".join(f"{at}:1013b4:0,{at}:1013b5:3" for at in (4000, 4600, 5200, 5800, 6400))
FOUR_MISSIONS = "6400:10c25d:3"     # the last mission that the record on the card offers, from 0
RESTART = 12        # periods from USER to the first root wait
CASES = {
    # name: capture arguments, start state, native inputs, USER call that ends the case
    "nocredit": (["--events", f"1200:coin1:6,{GAME}", "--after", "300", "--pixels", "60", "--wait-frames", "8630-8900",
                  "--stop", "16000"], "before_return", "0:8", 8622),
    "credit": (["--events", f"1200:coin1:6,1230:coin1:6,{GAME}", "--after", "300", "--pixels", "60", "--wait-frames",
                "8630-8900", "--stop", "16000"], "before_return", "0:8", 8622),
    "attract": (["--events", "", "--after", "760", "--pixels", "490", "--wait-frames", "4200-4480", "--display-frames",
                 "3722-4206", "--stop", "9000"], "before_return", "-", 4192),
    "coin_logo": (["--events", "r+100:coin1:6", "--after", "400", "--pixels", "130", "--display-frames", "3722-3842",
                   "--wait-frames", "3830-4100", "--stop", "9000"], "before_return", "COIN 3825", 3827),
    "coin_load": (["--events", "r+474:coin1:6", "--after", "800", "--pixels", "500", "--wait-frames", "4218-4500",
                   "--stop", "9000"], "before_return", "COIN 4199", 4206),
    # A game over with a formatted card in the slot: the record is saved, then the reminder of the card.
    "card": (["--events", f"{SHORT_GAME},7060:up:4,7100:a:6", "--pokes", ONE_LIFE, "--card", "empty", "--after", "300",
              "--pixels", "262", "--display-frames", "7394-7660", "--wait-frames", "7650-7690", "--stop", "8000"],
             "before_return", "-", 7654),
    "coin_attract": (["--events", "1100:coin1:6", "--stop", "1400", "--pixel-frames", "1098-1130", "--wait-frames",
                      "1090-1390"], "frame_1098", "COIN 1101", 1103),
}

# Sessions from the title's first root wait (frame 1215): button events, last frame.
SESSIONS = {
    "two_players": ("1200:coin1:6,1230:coin1:6,1300:start2:6,1700:a:6,2600:coin1:6,2650:coin1:6", 2700),
    "refusals": ("1200:coin1:6,1280:start2:6,1310:start1:3,1340:start1:6,1700:a:6,2400:start2:6,2500:coin1:6,2560:start1:6,"
                 "2620:start2:6,2700:coin1:2,2720:coin1:2,2760:start2:6", 2900),
    "both_starts": ("1200:coin1:6,1240:coin1:6,1270:coin1:6,1320:start1:8,1322:start2:4", 1400),
    "clock": ("1200:coin1:6,1700:coin1:1", 4600),
}


def random_play(first, last, seed):
    """Mostly walking right, with shots, jumps, grenades, ducking and aiming up."""
    pick, events, at = random.Random(seed), [], first
    while at < last:
        length, now = pick.randrange(20, 90), at
        events.append(f"{at}:{'right' if pick.random() < .8 else 'left'}:{length}")
        while now < at + length:
            events.append(f"{now}:{pick.choice('aaaaabbc')}:{pick.randrange(2, 5)}")
            now += pick.randrange(7, 18)
        if pick.random() < .3:
            events.append(f"{at + 4}:{pick.choice(['up', 'down'])}:{length // 2}")
        at += length + pick.randrange(0, 12)
    return ",".join(events)


CARD_LOAD = ("1200:coin1:6,1300:start1:4,1420:up:4,1440:down:4,1480:a:6,1580:up:4,1610:up:4,1640:down:4,1700:a:6,2000:a:6,"
             "2300:a:6")
CARD_AGAIN = "1200:coin1:6,1300:start1:6,1420:up:4,1460:a:6,1700:start1:6,1900:a:6,2400:a:6,2600:a:6"
CARD_UNUSED = "1200:coin1:6,1300:start1:4,1420:up:4,1460:a:6,1800:a:6"
# Whole scenes: capture arguments, first root wait, native frames per run.
MISSION_1 = "1200:coin1:6,1300:start1:4,1308:right:4,1330:a:4,1600:a:6"
SCENES = {
    "tutorial": (["--events", "1200:coin1:6,1300:start1:6", "--stop", "3600", "--wait-frames", "1296-3590", "--returns", "3"],
                 1308, 60),
    # Soldier Select and the Mission 1 opening with its raster shimmer, nobody at the controls.
    "opening": (["--events", MISSION_1, "--stop", "3600", "--wait-frames", "1296-3590", "--returns", "3"], 1310, 60),
    "play": (["--events", MISSION_1 + "," + random_play(2040, 4700, 7), "--stop", "4800", "--wait-frames", "2030-4790",
              "--returns", "3"], 2030, 60),
    # What the memory card adds: behind Soldier Select, and at the end of a game. A new card is formatted by the first save.
    "card_save": (["--events", f"{SHORT_GAME},7060:up:4,7100:a:6,7400:a:6", "--pokes", f"{ONE_LIFE},{FOUR_MISSIONS}", "--card", "empty", "--stop",
                   "7500", "--wait-frames", "6400-7490", "--returns", "9"], 6410, 60),
    "card_refused": (["--events", f"{SHORT_GAME},7100:a:6", "--pokes", ONE_LIFE, "--card", "empty", "--stop", "7400",
                      "--wait-frames", "6700-7390", "--returns", "9"], 6710, 60),
    "card_new": (["--events", f"{SHORT_GAME},7060:up:4,7100:a:6,7400:a:6", "--pokes", ONE_LIFE, "--card", "new", "--stop",
                  "7500", "--wait-frames", "6700-7490", "--returns", "9"], 6710, 60),
    # The record of card_save, taken from the card and left there.
    "card_load": (["--events", CARD_LOAD, "--card", str(CAPTURES / "card_save/card.neo"), "--stop", "3000", "--wait-frames",
                   "1290-2990", "--returns", "9"], 1310, 60),
    "card_unused": (["--events", CARD_UNUSED, "--card", str(CAPTURES / "card_save/card.neo"), "--stop", "2000", "--wait-frames",
                     "1290-1990", "--returns", "9"], 1310, 60),
    # A second game with that card, whose record replaces the first one, and a record that does not check.
    "card_again": (["--events", f"{CARD_AGAIN},7060:up:4,7100:a:6,7400:a:6", "--pokes", ONE_LIFE, "--card",
                    str(CAPTURES / "card_save/card.neo"), "--stop", "7500", "--wait-frames", "6900-7490", "--returns", "9"], 6910, 60),
    "card_damaged": (["--events", "1200:coin1:6,1300:start1:4,1480:a:6,1600:a:6", "--card", str(DAMAGED_CARD), "--stop", "1900",
                      "--wait-frames", "1290-1890", "--returns", "9"], 1310, 60),
    # The attract sequence's second loop, whose demo is table entry 1 (stage 7, area 2, two players), up to the third.
    "demo2": (["--events", "", "--returns", "9", "--stop", "8300", "--wait-frames", "4192-7700"], 4212, 60),
}
RANDOM_LAST = 7000      # the last period of a random play
AREA_FRAMES = 250       # periods between two area changes on the way to a later area
PAD = {"up": 1, "down": 2, "left": 4, "right": 8, "a": 0x10, "b": 0x20, "c": 0x40, "d": 0x80}
SYSTEM = {"start1": 1, "start2": 4, "coin1": 0x10}
# The raster shimmer's random wobble. The VBlank callback mixes in the D2 of the code it interrupted, which depends on 68000
# timing when that code is an actor. check_frame_lockstep.py compares these bytes with the recorded D2 instead.
# Its state outlives the effect. The mode byte and the 21 columns only matter while it runs, up to the next scene.
WOBBLE = set(range(0x5BE2, 0x5BEA))
WOBBLE_MODE = 0x13
WOBBLE_COLUMNS = 21
SHIMMER_CALLBACK = bytes.fromhex("000537ec")
# The boss tune's delay 0x0D7ADA counts down by the periods the frame before took (0x00170E), like PERIOD_CLOCKS: the
# original spends one more where the 68000 was late, which native play never is.
TUNE_WAITS, TUNE_DELAY = bytes.fromhex("000d7ada"), 0x6E
COLUMNS = ["request", "mode", "fd80", "timer", "credits", "slots", "startmask", "fdb4", "select", "fec5"]


def tune_delays(ram):
    """The bytes of every boss tune delay that may differ from the original by its late frames."""
    slots = (at for at in range(0x10A4, 0x8000, 0xA8) if ram[at:at + 4] == TUNE_WAITS)
    return {at + TUNE_DELAY + n for at in slots for n in range(2)}


def words(data):
    return [data[i] << 8 | data[i + 1] for i in range(0, len(data), 2)]


def load_state(path):
    data = path.read_bytes()
    display = data[0x10004 + 36:]
    return data[:0x10000], words(display[:VRAM_WORDS * 2]), display[VRAM_WORDS * 2:]


def ensure(name):
    if not (CAPTURES / name / f"{CASES[name][1]}.bin").is_file():
        shutil.rmtree(CAPTURES / name, ignore_errors=True)
        subprocess.run([sys.executable, str(ROOT / "tools/capture_system_return.py"), name, *CASES[name][0]], check=True)


def check(name, probe, verbose):
    capture, (_, start_name, script, user) = CAPTURES / name, CASES[name]
    calls = [(int(line.split()[0]), line.split()[2]) for line in (capture / "calls.txt").read_text().splitlines()]
    # The frame in which the cartridge lost control: SYSTEM_RETURN, or a coin's DEMO_END.
    event = "SYSTEM_RETURN" if start_name == "before_return" else "DEMO_END"
    left = max(frame for frame, call in calls if frame <= user and call == event)
    if (user, "USER") not in calls:
        return [f"the capture does not call USER in frame {user}"]
    entry = sum(call == "USER" and frame <= user for frame, call in calls)
    waits = [capture / f"wait_{entry}_{n}.bin" for n in range(4)]
    waits += sorted((path for path in capture.glob("frame_*.bin") if int(path.stem[6:]) > user),
                    key=lambda path: int(path.stem[6:]))
    failures = []
    with tempfile.TemporaryDirectory(dir=CAPTURES) as temp:
        out = Path(temp)
        to_wait = user + RESTART - left
        periods = 4 + to_wait + 2 * len(waits)

        def play(script_text):
            run = subprocess.run([str(probe), "playtrace", str(ROOT / "ROM/extracted"), str(capture / f"{start_name}.bin"),
                                  str(periods), script_text, str(out)], capture_output=True, text=True)
            if run.returncode or "STOP" in run.stdout:
                raise RuntimeError(f"native play stopped: {run.stdout.strip()} {run.stderr.strip()}")
            return [(out / f"ram_{p}.bin").read_bytes() for p in range(periods)]

        if script.startswith("COIN"):
            # The native period of the coin follows from the start state: its root wait is over at the next VBlank.
            coin = int(script.split()[1])
            before = int(start_name[6:]) + 1 if start_name.startswith("frame_") else None
            if before is None:
                before = left - next(p for p, state in enumerate(play("-")) if state[-1])
            script = f"{coin - before}:0:10,{coin - before + 6}:0:0"
        card = card_entry(capture, left)
        states = play((script if script != "-" else "0:0") + card if card else script)
        start = next(p for p, state in enumerate(states) if state[-1])      # the period that lost control
        pictures = displays = 0
        for k in range(to_wait + 1):
            reference = capture / f"pixels_{left + k + 1}.bin"
            if reference.is_file():
                pictures += 1
                differing = sum(a != b for a, b in zip((out / f"pixels_{start + k}.bin").read_bytes(), reference.read_bytes()))
                if differing:
                    failures.append(f"picture {k} periods after the event: {differing} bytes differ")
            display = capture / f"display_{left + k}.bin"
            if display.is_file() and 0 < k < user - left:
                displays += 1
                native, (_, original, palettes) = words((out / f"vram_{start + k}.bin").read_bytes()), load_state(display)
                bad = [i for i in range(VRAM_WORDS) if native[i] != original[i] and i not in SPRITE_LISTS]
                if bad:
                    failures.append(f"VRAM {k} periods after the event: {len(bad)} words differ, first {bad[0]:04x}")
                if states[start + k][0x10000:0x10000 + 4 * PALETTE_WORDS] != palettes:
                    failures.append(f"palettes {k} periods after the event differ")
        # Root waits: the first one ends the system ROM's turn, later ones follow each native logic frame.
        native = [states[start + to_wait]]
        for p in range(start + to_wait + 1, periods):
            if states[p][-2] != states[p - 1][-2]:
                native.append(states[p])
        exact, note = 0, ""
        for index, (state, path) in enumerate(zip(native, waits)):
            original = load_state(path)[0]
            bad = [i for i in range(0x10000) if state[i] != original[i] and i not in STACK and i not in SYSTEM_PRIVATE
                   and 0x100000 + i not in DEAD_SCRATCH and i not in (PERIOD_CLOCKS if index else {0xC247})]
            exact += not bad
            if bad and index > 4 and exact == index:
                took = int(path.stem[6:]) - int(waits[index - 1].stem[6:])
                if took > 2:
                    note = f"; the original then takes {took} periods for one frame"
                    break
            if bad:
                failures.append(f"root wait {index} ({path.stem}): {len(bad)} bytes differ: " +
                                " ".join(f"{i:04x}:{state[i]:02x}/{original[i]:02x}" for i in bad[:12]))
        print(f"{name}: {pictures} pictures, {displays} display states, "
              f"{exact}/{index if note else min(len(native), len(waits))} root waits exact{note}")
    return failures if verbose else failures[:12]


def capture_session(name):
    events, stop = SESSIONS[name]
    directory = CAPTURES / f"session_{name}"
    if not (directory / "trace.csv").is_file() or not (directory / "wait_2_0.bin").is_file():
        shutil.rmtree(directory, ignore_errors=True)
        subprocess.run([sys.executable, str(ROOT / "tools/capture_system_return.py"), directory.name, "--events", events,
                        "--stop", str(stop), "--waits", "1"], check=True)


def input_script(events, first, last=None):
    """The capture's button events for a native run whose period 0 starts with MAME's VBlank `first`. What changes after
    the VBlank `last` is left out: the original did not see it before its wait there, however long native play needs. A coin
    that was already in the slot at the start has been counted."""
    held, script = [], []
    if not events:
        return "-"
    for event in events.split(","):
        at, button, length = event.split(":")
        begin = int(at) + 1 - first
        if begin >= 0 or not button.startswith("coin"):
            held.append((begin, begin + int(length), button))
    edges = {max(edge, 0) for begin, end, _ in held for edge in (begin, end) if last is None or edge <= last - first}
    for period in sorted(edges | {0}):
        down = {button for begin, end, button in held if begin <= period < end}
        script.append(f"{period}:{sum(PAD.get(button, 0) for button in down):x}:{sum(SYSTEM.get(button, 0) for button in down):x}")
    return ",".join(script)


def check_session(name, probe, verbose):
    events, stop = SESSIONS[name]
    directory = CAPTURES / f"session_{name}"
    rows = [line.split(",") for line in (directory / "trace.csv").read_text().splitlines()[1:]]
    original = {int(row[0]): row[1:1 + len(COLUMNS)] for row in rows}
    first = 1216        # the VBlank that starts native period 0; the trace names a period by the VBlank that ends it
    run = subprocess.run([str(probe), "playsystem", str(ROOT / "ROM/extracted"), str(directory / "wait_2_0.bin"),
                          str(stop - first), input_script(events, first)], capture_output=True, text=True, check=True)
    failures, exact = [], 0
    for line in run.stdout.splitlines():
        fields = line.split(",")
        if len(fields) != len(COLUMNS) + 1:
            continue
        frame, native = first + int(fields[0]) + 1, fields[1:]
        expected = list(original[frame])
        expected[4] = expected[4][:2]
        bad = [f"{COLUMNS[i]} {native[i]}/{expected[i]}" for i in range(len(COLUMNS)) if native[i] != expected[i]]
        exact += not bad
        if bad:
            failures.append(f"frame {frame}: {', '.join(bad)}")
    print(f"session {name}: {exact}/{stop - first} periods exact")
    if exact + len(failures) != stop - first:
        failures.append(run.stdout.splitlines()[-2])
    return failures if verbose else failures[:12]


def capture_scene(name):
    if not any((CAPTURES / name).glob("frame_*.bin")):
        shutil.rmtree(CAPTURES / name, ignore_errors=True)
        subprocess.run([sys.executable, str(ROOT / "tools/capture_system_return.py"), name, *SCENES[name][0]], check=True)


def card_entry(directory, frame):
    """The memory card in the slot at that frame, for a native input script."""
    cards = sorted((int(path.stem[5:]), path) for path in directory.glob("card_*.bin"))
    held = [path for at, path in cards if at <= frame]
    return f",0:card={held[-1].read_bytes().hex()}" if held else ""


def wait_is_over(path):
    with path.open("rb") as state:
        state.seek(0x8D)
        return bool(state.read(1)[0] & 0x80)


def check_scene(name, probe, verbose):
    arguments, first, size = SCENES[name]
    events = arguments[arguments.index("--events") + 1]
    waits = sorted((int(path.stem[6:]), path) for path in (CAPTURES / name).glob("frame_*.bin"))
    waits = [wait for wait in waits if wait[0] >= first]
    parts, alone, skipped = [[waits[0]]], [], 0
    for wait in waits[1:]:
        periods = wait[0] - parts[-1][-1][0]
        # A run cannot start where the original's wait was already over: it read the buttons a period earlier.
        if periods > 2 or len(parts[-1]) == 1 and wait_is_over(parts[-1][0][1]):
            if wait_is_over(parts[-1][-1][1]) or wait_is_over(wait[1]) or periods > LONGEST_FRAME:
                skipped += 1
            else:
                alone.append((parts[-1][-1], wait))
            parts.append([wait])
            continue
        parts[-1].append(wait)
        if len(parts[-1]) > size or periods == 1:   # one period: the original caught up after its wait came late
            parts.append([wait])

    def run(part):
        failures = []
        if len(part) < 2:
            return failures
        with tempfile.TemporaryDirectory(dir=CAPTURES) as temp:
            periods = 2 * len(part) + 4
            script = input_script(events, part[0][0] + 1, part[-1][0]) + card_entry(CAPTURES / name, part[0][0])
            play = subprocess.run([str(probe), "playtrace", str(ROOT / "ROM/extracted"), str(part[0][1]), str(periods), script,
                                   temp], capture_output=True, text=True)
            if play.returncode or "STOP" in play.stdout:
                return [f"native play from {part[0][0]} stopped: {play.stdout.strip()} {play.stderr.strip()}"]
            native = {}
            for p in range(periods):
                state = (Path(temp) / f"ram_{p}.bin").read_bytes()
                native.setdefault(state[0x0F], []).append((state, Path(temp) / f"vram_{p}.bin"))
            shimmer = load_state(part[0][1])[0][0x06:0x0A] == SHIMMER_CALLBACK
            for frame, path in part[1:]:
                ram, vram, _ = load_state(path)
                samples = native.get(ram[0x0F])
                if not samples:
                    failures.append(f"frame {frame}: native play has no frame with the clock {ram[0x0F]}")
                    continue
                wobble, columns = WOBBLE, set()
                shimmer, shimmered = ram[0x06:0x0A] == SHIMMER_CALLBACK, shimmer
                if shimmer or shimmered:
                    wobble = WOBBLE | {WOBBLE_MODE}
                    columns = {ram[0x5BEA + 4 * k] << 8 | ram[0x5BEB + 4 * k] for k in range(WOBBLE_COLUMNS)}
                delays = tune_delays(ram)
                bad = [i for i in range(0x10000) if all(state[i] != ram[i] for state, _ in samples) and i not in STACK
                       and i not in SYSTEM_PRIVATE and 0x100000 + i not in DEAD_SCRATCH and i not in PERIOD_CLOCKS
                       and i not in wobble and i not in delays]
                drawn = min(([i for i in range(VRAM_WORDS) if shown[i] != vram[i] and i not in SPRITE_LISTS and i not in columns]
                             for shown in (words(display.read_bytes()) for _, display in samples)), key=len)
                if bad:
                    failures.append(f"frame {frame}: {len(bad)} bytes, first {', '.join(f'{0x100000 + i:06x}' for i in bad[:6])}")
                if drawn:
                    failures.append(f"frame {frame}: VRAM {len(drawn)} words, first {', '.join(f'{i:04x}' for i in drawn[:6])}")
        return failures

    late = []

    def run_alone(pair):
        failures = play_alone(pair, 1)
        # Showing hundreds of sprites can take the original's VBlank interrupt a whole period (P1 0x07F9C4). Its root
        # then reads the buttons after the next VBlank (runtime::OriginalPacing::starts_late).
        if failures and pair[1][0] - pair[0][0] > 2 and not play_alone(pair, 2):
            late.append(pair[1][0])
            return []
        return failures

    def play_alone(pair, reads):
        (before, start), (frame, path) = pair
        ram = load_state(path)[0]
        with tempfile.TemporaryDirectory(dir=CAPTURES) as temp:
            periods = frame - before + 1    # a change of scene takes native play just as long
            play = subprocess.run([str(probe), "playtrace", str(ROOT / "ROM/extracted"), str(start), str(periods),
                                   input_script(events, before + reads) + card_entry(CAPTURES / name, before), temp],
                                  capture_output=True, text=True)
            if play.returncode or "STOP" in play.stdout:
                return [f"frame {frame}: native play from {before} stopped: {play.stdout.strip()} {play.stderr.strip()}"]
            states = [(Path(temp) / f"ram_{p}.bin").read_bytes() for p in range(periods)]
        around_vblank = states[frame - before - 1 - reads:frame - before + 1 - reads]
        states = [state for state in states if state[0x0F] == ram[0x0F]]
        if not states:
            return [f"frame {frame}: native play from {before} has no frame with the clock {ram[0x0F]}"]
        wobble = WOBBLE | {WOBBLE_MODE} if SHIMMER_CALLBACK in (ram[0x06:0x0A], states[0][0x06:0x0A]) else WOBBLE
        delays = tune_delays(ram)
        bad = [i for i in range(0x10000) if all(state[i] != ram[i] for state in states) and i not in STACK
               and i not in SYSTEM_PRIVATE and 0x100000 + i not in DEAD_SCRATCH and i not in PERIOD_CLOCKS
               and i != SOUND_READ and i not in wobble and i not in VBLANK_SAMPLES and i not in delays]
        bad += [i for i in sorted(VBLANK_SAMPLES - SYSTEM_PRIVATE) if all(state[i] != ram[i] for state in around_vblank)]
        return [f"frame {frame}: {len(bad)} bytes after {frame - before} periods, first "
                f"{', '.join(f'{0x100000 + i:06x}' for i in bad[:6])}"] if bad else []

    with ThreadPoolExecutor(3) as pool:
        failures = [line for lines in pool.map(run, parts) for line in lines]
        failures += [line for lines in pool.map(run_alone, alone) for line in lines]
    compared = sum(len(part) - 1 for part in parts) + len(alone)
    wrong = len({line.split(":")[0] for line in failures})
    print(f"scene {name}: {compared - wrong}/{compared} root waits exact, {len(alone)} of them overruns, {skipped} not compared"
          + (f"; {len(late)} read the buttons a period late: {', '.join(map(str, sorted(late)[:12]))}" if late else ""))
    return failures if verbose else failures[:12]


def random_scene(kind, seed, place="1.0", invincible=False, last=RANDOM_LAST, state=None):
    """Add a scene of random play: "solo", "continues" (coins and Start presses) or "two" players. `place` is MISSION.AREA.
    A later mission is started during the Mission 1 opening by the director's own next-mission state 0x08F54E, and a
    later area by the byte 0x10C31D that a way out sets. Nothing is written from the first compared root wait on. A start
    `state` replaces the original's own at that root wait: this reaches places random play does not."""
    mission, area = (int(part) for part in place.split("."))
    start, first, pokes = MISSION_1, 2030, []
    if mission > 1:
        first = 2060
        pokes += [(1900, 0x10C31E, 0), (1900, 0x10C31F, mission - 2), (1900, 0x1013BA, 0), (1900, 0x1013BB, 0)]
        pokes += [(1900, 0x101344 + n, byte) for n, byte in enumerate((0x00, 0x08, 0xF5, 0x4E))]
    for n in range(area):
        pokes.append((first, 0x10C31D, 0xFF))
        first += AREA_FRAMES if n + 1 < area else 10
    if invincible:
        pokes.append((first - 5, 0x10F000, 0x80))
    if kind == "two":
        start = start.replace("1200:coin1:6", "1200:coin1:6,1230:coin1:6").replace("start1", "start2")
    events = [start, random_play(first + 10, last, seed)]
    if kind == "continues":
        events += ["2500:coin1:6", "3300:coin1:6", "4100:coin1:6"] + [f"{at}:start1:4" for at in range(2600, last, 97)]
    name = f"random_{kind}_{seed}" + (f"_{place}" if place != "1.0" else "") + ("_invincible" if invincible else "") + (
        f"_{state.stem}" if state else "")
    SCENES[name] = (["--events", ",".join(events), "--stop", str(last + 100), "--wait-frames", f"{first}-{last + 90}",
                     "--returns", "3", "--pokes", ",".join(f"{at}:{address:x}:{byte:x}" for at, address, byte in pokes),
                     *(["--load", str(state)] if state else [])],
                    first, 60)
    return name


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("cases", nargs="*", help="cases, sessions and scenes; default: all")
    parser.add_argument("--random", metavar="KIND:SEED[:MISSION.AREA]", action="append", default=[],
                        help="new random play of Mission 1 or from the given area (counted from 0) on, KIND being solo, "
                             "continues or two (players); repeatable. The capture (up to 350 MB) is deleted when it matches")
    parser.add_argument("--invincible", action="store_true", help="random play with the game's own debug bit 7 of 0x10F000 "
                        "set: nothing hurts the players")
    parser.add_argument("--last", type=int, default=RANDOM_LAST, help="the last period of a random play")
    parser.add_argument("--start", type=Path, help="start random play from this start state, loaded into MAME too")
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()
    fresh = [random_scene(kind, int(seed), *place, invincible=args.invincible, last=args.last, state=args.start)
             for kind, seed, *place in (play.split(":") for play in args.random)]
    args.cases = args.cases + fresh or [*CASES, *SESSIONS, *SCENES]

    def run(name):
        try:
            if name in SCENES:
                return check_scene(name, args.probe.resolve(), args.verbose)
            if name in SESSIONS:
                return check_session(name, args.probe.resolve(), args.verbose)
            return check(name, args.probe.resolve(), args.verbose)
        except RuntimeError as error:
            return [str(error)]

    if any(str(CAPTURES / "card_save") in " ".join(SCENES[name][0]) or str(DAMAGED_CARD) in SCENES[name][0] for name in args.cases if name in SCENES):
        capture_scene("card_save")      # its card is another recording's
        card = bytearray((CAPTURES / "card_save/card.neo").read_bytes())
        card[0x150] ^= 0x55             # in the record's name
        DAMAGED_CARD.write_bytes(card)
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(lambda name: capture_session(name) if name in SESSIONS else
                      capture_scene(name) if name in SCENES else ensure(name), args.cases))
        results = dict(zip(args.cases, pool.map(lambda name: [] if name in SCENES else run(name), args.cases)))
    results.update({name: run(name) for name in args.cases if name in SCENES})      # these use three processes each
    failed = False
    for name in fresh:
        if not results[name]:
            shutil.rmtree(CAPTURES / name)
    for name, lines in results.items():
        for line in lines:
            failed = True
            print(f"  {name}: {line}")
    print("FAIL" if failed else "PASS  Native play matches MAME")
    raise SystemExit(failed)


if __name__ == "__main__":
    main()
