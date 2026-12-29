#!/usr/bin/env python3
"""Compare native play from power-on with silent MAME: the hardware test, the NEO-GEO logo and the first attract loop.

Native play starts once, at power-on, and is never set back to the original's state. Nobody touches the controls.
  * pictures: every display period up to the first loaded scene of the attract sequence, pixel by pixel;
  * the same pictures around the test of a memory card, which takes longer, most of all with one that was never formatted;
  * sound commands of the system ROM: their values and periods;
  * complete work RAM after every logic frame of the first attract loop, in order. The original's root wait may lie before
    or after a VBlank, so each byte must equal the native one before or after it. Left out, as in check_system_return.py:
    the stack, the system ROM's private bytes, the clocks that count display periods, the terrain solver's dead scratch,
    the sound queue's read position and the raster shimmer's random wobble.
  * the same loop on a machine whose backup RAM holds other high scores and another random seed (--scores in
    capture_system_return.py): what the system ROM restores at power-on, against hal::BackupMemory.
Frames that kept the original busy are timed by a model (runtime/original_pacing.h). How far the two clocks drift apart is
printed and does not fail the check.

The five recordings (850 MB) are made on demand under build/system_return/ and deleted when everything matches, unless
--keep is given. They must not be committed. The pictures need ROM/extracted/sfix.sfix (tools/extract_rom.py).
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

from audit_recomp import ROOT
from capture_system_return import formatted_card
from check_system_return import (CAPTURES, DEAD_SCRATCH, PERIOD_CLOCKS, SHIMMER_CALLBACK, SOUND_READ, STACK, SYSTEM_PRIVATE,
                                 VBLANK_SAMPLES, WOBBLE, WOBBLE_COLUMNS, WOBBLE_MODE)

PICTURES = 758          # display periods; the next ones depend on when a slow frame appears
CARD_PICTURES = (230, 262)      # around the hardware test of the memory card
LAST_WAIT = 3722        # the attract sequence returns to the system ROM in period 3723
RECORD = 0x10004
SYSTEM_SOUNDS = [(237, 1), (240, 3), (240, 3), (247, 2), (707, 3)]     # recorded at port 0x320000
# Flags and the random seed as a game leaves them, then ten rows with other scores and names than the cartridge's own.
SCORES = "00007f000000beef0000" + "".join(f"{0x98765432 - row * 0x10000000:08x}{0x41 + row:02x}{0x5a - row:02x}{0x4d:02x}"
                                          f"{row % 4:02x}{row % 6:02x}00" for row in range(10)) + "0000" * 5
RECORDINGS = {
    "power_on_pictures": ["--pixel-frames", f"1-{PICTURES}", "--stop", str(PICTURES + 2)],
    "power_on_waits": ["--wait-frames", f"715-{LAST_WAIT}", "--stop", str(LAST_WAIT + 2)],
    "power_on_new_card": ["--pixel-frames", f"{CARD_PICTURES[0] + 1}-{CARD_PICTURES[1]}", "--stop", "270", "--card", "new"],
    "power_on_card": ["--pixel-frames", f"{CARD_PICTURES[0] + 1}-{CARD_PICTURES[1]}", "--stop", "270", "--card", "empty"],
    "power_on_scores": ["--wait-frames", f"715-{LAST_WAIT}", "--stop", str(LAST_WAIT + 2), "--scores", SCORES],
}
LEFT_OUT = set(STACK) | SYSTEM_PRIVATE | PERIOD_CLOCKS | VBLANK_SAMPLES | {SOUND_READ} | {at - 0x100000 for at in DEAD_SCRATCH}
VBLANKS = 0x8A          # since the frame began
PALETTES_READY, PALETTE_CHANGED = 0xC247, range(0xA21A, 0xA21A + 256 * 32, 32)
SHIMMER = WOBBLE | {WOBBLE_MODE} | {0x5BEA + 4 * column + n for column in range(WOBBLE_COLUMNS) for n in range(4)}


def record(name):
    if (CAPTURES / name / "mame.log").exists():
        return
    subprocess.run([sys.executable, str(ROOT / "tools/capture_system_return.py"), name, "--events", "", "--returns", "9",
                    "--used-machine", *RECORDINGS[name]], check=True)


def run(command):
    result = subprocess.run([str(part) for part in command], capture_output=True, text=True)
    if result.returncode or "STOP" in result.stdout:
        raise SystemExit(f"FAIL: {result.stdout.strip()} {result.stderr.strip()}")
    return result.stdout


def check_pictures(probe, temp, recording="power_on_pictures", periods=(0, PICTURES), script="-"):
    first, last = periods
    run([probe, "--original-pacing", "playtrace", ROOT / "ROM/extracted", "machine", last, script, temp])
    # The n-th saved picture of the recording is that of the period before.
    wrong = [n for n in range(first, last) if (temp / f"pixels_{n}.bin").read_bytes() !=
             (CAPTURES / f"{recording}/pixels_{n + 1}.bin").read_bytes()]
    print(f"pictures{recording.removeprefix('power_on').removesuffix('pictures').replace('_', ' ').rstrip()}: {last - first - len(wrong)}/{last - first} exact")
    return [f"picture {n} differs" for n in wrong]


def check_sounds(probe):
    output = run([probe.with_name("sound_probe.exe" if sys.platform == "win32" else "sound_probe"), "session",
                  ROOT / "ROM/extracted", "machine", "712", "-"])
    commands = [(int(period), int(value, 16)) for period, value in re.findall(r"^COMMAND (\d+) (\w+)", output, re.M)]
    print(f"system ROM sound commands: {'exact' if commands == SYSTEM_SOUNDS else commands}")
    return [] if commands == SYSTEM_SOUNDS else ["sound commands differ"]


def check_logic(probe, temp, recording="power_on_waits", script="-"):
    log = temp / "logic.bin"
    run([probe, "--original-pacing", "playlogic", ROOT / "ROM/extracted", "machine", LAST_WAIT + 40, script, log])
    capture = CAPTURES / recording
    waits = [int(line.split()[0]) for line in (capture / "calls.txt").read_text().splitlines() if "ROOT_WAIT" in line]
    failures, compared, same_length, later, drift, starts = [], 0, 0, 0, 0, [waits[0] + 1]
    with log.open("rb") as native:
        def state(index):
            native.seek(index * RECORD)
            data = native.read(RECORD)
            return data[:0x10000], int.from_bytes(data[0x10000:], "big")
        for k in range(1, len(waits)):
            # The k-th wait follows the k-th logic frame. A frame starts two periods after the one before it, or in the
            # VBlank that ends a later wait.
            starts.append(max(starts[-1] + 2, waits[k] + 1))
            path = capture / (f"wait_1_{k}.bin" if k < 4 else f"frame_{waits[k]}.bin")
            if not path.exists():
                raise SystemExit(f"FAIL: incomplete recording: {path}")
            ram = path.read_bytes()[:0x10000]
            (after, period), (before_next, last) = state(2 * k - 2), state(2 * k - 1)
            if not after:
                raise SystemExit(f"FAIL: native play has only {k - 1} of {len(waits) - 1} logic frames")
            if not before_next:     # the last frame before the return to the system ROM
                before_next, last = after, period + starts[k] - starts[k - 1] - 1
            shimmer = SHIMMER if SHIMMER_CALLBACK in (ram[6:10], after[6:10]) or ram[WOBBLE_MODE] else set()
            bad = [i for i in range(0x10000) if ram[i] != after[i] and ram[i] != before_next[i] and i not in LEFT_OUT
                   and i not in shimmer]
            # The samples can lie on either side of the VBlank that copies palettes: the pacing model holds "palettes to copy"
            # back until the original would have raised it, and where a VBlank came before the original's wait, it may already
            # have copied them and cleared their changed bits, a VBlank before the model has them ready. The attract loop in
            # check_full_play.py, with the original's own timing, has no such allowance.
            if last > period + 1 and ram[PALETTES_READY] == 0xFF:
                bad = [i for i in bad if i != PALETTES_READY]
            if ram[VBLANKS] != 0:
                marks = {i for i in bad if i in PALETTE_CHANGED and ram[i] == after[i] & 0x7F}
                later += bool(marks)
                bad = [i for i in bad if i not in marks]
            compared += 1
            same_length += last + 1 - period == starts[k] - starts[k - 1]
            drift = last + 1 - starts[k]
            if bad:
                failures.append(f"logic frame {k} (period {waits[k]}): {len(bad)} bytes, first "
                                + ", ".join(f"{0x100000 + i:06x}" for i in bad[:6]))
    print(f"logic frames{' with saved scores' if script != '-' else ''}: {compared - len(failures)}/{compared} exact without setting native play back; "
          f"{same_length} last as long as the original's, {drift:+} periods apart at the end; "
          f"in {later} the model copies palettes a VBlank later")
    return failures


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/display_probe.exe")
    parser.add_argument("--keep", action="store_true", help="keep the recordings")
    args = parser.parse_args()
    if not (ROOT / "ROM/extracted/sfix.sfix").exists():
        raise SystemExit("FAIL: ROM/extracted/sfix.sfix is missing; see tools/extract_rom.py --system-zip")
    probe = args.probe.resolve()
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(record, RECORDINGS))
    with tempfile.TemporaryDirectory(dir=CAPTURES) as temp:
        folders = [Path(temp) / name for name in ("pictures", "logic", "scores", "new_card", "card")]
        for folder in folders:
            folder.mkdir()
        with ThreadPoolExecutor(5) as pool:
            jobs = [pool.submit(check_pictures, probe, folders[0]), pool.submit(check_logic, probe, folders[1]),
                    pool.submit(check_logic, probe, folders[2], "power_on_scores", f"0:save={SCORES}"),
                    pool.submit(check_pictures, probe, folders[3], "power_on_new_card", CARD_PICTURES, "0:card="),
                    pool.submit(check_pictures, probe, folders[4], "power_on_card", CARD_PICTURES, f"0:card={formatted_card().hex()}"),
                    pool.submit(check_sounds, probe)]
            failures = [line for job in jobs for line in job.result()]
    for line in failures[:20]:
        print("  " + line)
    if failures:
        raise SystemExit(f"FAIL: {len(failures)} differences")
    if not args.keep:
        for name in RECORDINGS:
            shutil.rmtree(CAPTURES / name)
    print("PASS")


if __name__ == "__main__":
    main()
