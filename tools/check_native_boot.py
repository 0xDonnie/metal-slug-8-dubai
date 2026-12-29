"""Exercise cartridge startup and all six mission choices without a recording or a window."""
import argparse
from pathlib import Path
import re
import subprocess
import tempfile


ROOT = Path(__file__).resolve().parents[1]
BUILD = ROOT / "build"
DEFAULT_PROBE = BUILD / "Release" / "display_probe.exe"


def read(data, offset, size=4):
    return int.from_bytes(data[offset:offset + size], "big")


def require(condition, message):
    if not condition:
        raise AssertionError(message)


def check(probe, roms, work, title_reference=None):
    p1 = (roms / "241-p1.be.bin").read_bytes()

    def play(name, count, script="-"):
        pixels, state = work / (name + ".rgb"), work / (name + ".ram")
        result = subprocess.run([probe, "play", roms, "boot", str(count), script, pixels, state],
                                cwd=work, text=True, capture_output=True)
        match = re.search(rf"^PERIODS {count} LOGIC_FRAMES (\d+) RUNNING$", result.stdout, re.M)
        require(result.returncode == 0 and match, f"{name} failed\n{result.stdout}{result.stderr}")
        ram, rgb = state.read_bytes(), pixels.read_bytes()
        require(len(ram) == 65536 and len(rgb) == 320 * 224 * 3, name + " incomplete output")
        require(len(set(zip(rgb[0::3], rgb[1::3], rgb[2::3]))) > 32, name + " missing scene")
        return ram, rgb, int(match[1])

    # Native period zero lines up with the first root wait at reference frame 1215.
    before, _, _ = play("before_tick", 58)
    after, _, _ = play("after_tick", 59)
    require(read(before, 0xFDDA, 2) == 0x3000 and read(after, 0xFDDA, 2) == 0x293B,
            "wrong first BCD second or VBlank divider")
    off, blank, _ = play("blank", 1342)
    on, prompt, _ = play("prompt", 1362)
    require(read(off, 0xFDDA, 2) == 0x0824 and read(on, 0xFDDA, 2) == 0x0810, "wrong TIME 08 phase")
    require(on[0xFD91] == 2 and read(on, 0xFDB0) == 0x01000000 and on[0x11BB] == 1,
            "wrong credit display or 1P start mask")
    row = 320 * 3
    require(blank != prompt and blank[:192*row] == prompt[:192*row] and blank[200*row:] == prompt[200*row:],
            "start prompt must blink only on the prompt row")
    if title_reference:
        for name, pixels in (("title", prompt), ("blank", blank)):
            expected = (title_reference / (name + ".rgb")).read_bytes()
            require(len(expected) == len(pixels), name + " incomplete reference")
            differences = sum(pixels[i:i+3] != expected[i:i+3] for i in range(0, len(pixels), 3))
            require(not differences, f"{name} differs from MAME at {differences} pixels")
        print("PASS  TIME 08 matches MAME pixel for pixel with the prompt visible and hidden")
    expired, _, _ = play("timeout", 2040)
    require(read(expired, 0x114C) == 0x8EBF6 and read(expired, 0xFDDA, 2) == 0 and read(expired, 0xFDB0) == 0,
            "title timeout did not spend the credit and start HOW TO PLAY")
    print("PASS  Single-credit title, countdown, blink and automatic start")

    title, logo, ticks = play("title", 90)
    held, menu, paused = play("held", 120, "90:0:1")
    cancel, back, resumed = play("cancel", 150, "90:0:1,94:0:0,98:20,102:0")
    require(read(title, 0x114C) == read(cancel, 0x114C) == 0x8E972, "cancel did not return to title")
    require(held == title and ticks == paused < resumed, "held Start advanced the cartridge")
    require(menu != logo and back != menu, "menu did not open and close")
    require(read(cancel, 0xFDDA, 2) == 0x2824 and cancel[0x11BB] == 1, "cancel lost time or credit")
    start = "90:0:1,94:0:0,"
    confirm = "120:10,124:0"
    # Check the live actors even without MAME. Each period is counted from cold boot.
    checks = {
        534: (0x1734, 0x87CA4), 594: (0x1494, 0x93FEA), 1134: (0x1494, 0x9482E),
        1314: (0x1734, 0x88576), 1374: (0x1734, 0x88198), 1855: (0x1734, 0x88802),
        1915: (0x1494, 0x949D2), 2334: (0x28EC, 0x87DDE), 2383: (0x28EC, 0x88A76),
    }
    references = {}
    if title_reference and (title_reference / "scene_2580.rgb").is_file():
        # Fixed relative timing until the incoming round. The original loses display
        # periods during the two blasts. Compare later events at matching display phases.
        references = {frame - 2466: frame for frame in range(2640, 4261, 60)}
        references.update({1855: 4320, 1915: 4380, 1975: 4440, 2142: 4620, 2202: 4680, 2383: 4860})
    for period in sorted(checks.keys() | references.keys()):
        lesson, screen, _ = play(f"lesson{period}", period, start + confirm)
        require(read(lesson, 0x114C) == 0x8EBF6 and read(lesson, 0x168C) == 0xC5418,
                f"tutorial controller missing at period {period}")
        if period in checks:
            actor, handler = checks[period]
            require(read(lesson, actor) == handler, f"unexpected actor {actor:x} at period {period}")
        if period in references:
            reference = references[period]
            expected = (title_reference / f"scene_{reference}.rgb").read_bytes()
            require(screen == expected, f"HOW TO PLAY differs at MAME frame {reference}")
    if references:
        print(f"PASS  {len(references)} HOW TO PLAY reference screens match MAME pixel for pixel")
    held, _, _ = play("held_confirm", 594, start + "120:10")
    require(read(held, 0x168C) == 0xC5418, "holding confirm skipped HOW TO PLAY")
    finished, _, _ = play("finish", 3000, start + confirm)
    # P1 retains 0x10E7E2 == 0xC5280 through Soldier Select (Soldier Select reads 0x10651F directly)
    # and clears it at 0x08F0A8/0x08F1A8 when Mission 1 initializes.
    require(read(finished, 0x114C) == 0x8EC64,
            "natural tutorial completion did not enter Soldier Select")
    after_lesson, _, _ = play("after_lesson", 3800, start + confirm + ",3010:10,3016:0,3700:8")
    require(read(after_lesson, 0x114C) == 0x8EC88 and read(after_lesson, 0xC31E, 2) == 0 and
            read(after_lesson, 0xE7E2) == 0 and read(after_lesson, 0x1494) not in (0, 0x214A),
            "Mission 1 did not start after the full tutorial")
    print("PASS  HOW TO PLAY, held confirmation, both tanks, natural exit and Mission 1")
    confirm += ",140:20,144:0"
    select, portraits, _ = play("soldier", 360, start + confirm)
    require(read(select, 0x114C) == 0x8EC64 and portraits != logo, "missing Soldier Select")
    require(read(select, 0xFDDA, 2) == 0 and read(select, 0xFDB0) == 0, "Start did not consume the credit")
    print("PASS  Title, held Start, cancel and Soldier Select")

    characters = set()
    for slot in range(4):
        moves = "".join(f",{350 + 10 * n}:8,{354 + 10 * n}:0" for n in range(slot))
        player, _, _ = play(f"portrait{slot}", 1000, start + confirm + moves + ",390:10,396:0")
        require(player[0x11F4 + 0x81] == slot, "wrong portrait selected")
        character = read(player, 0x1494 + 0x6C, 2)
        require(character == player[0x11F4 + 0x80], "player did not inherit the selected soldier")
        characters.add(character)
    require(characters == set(range(4)), "Soldier Select did not reach all four characters")
    print("PASS  All four soldier choices carried into Mission 1")

    scenes = set()
    for index in range(6):
        choices = "".join(f"{98 + n * 4}:8,{100 + n * 4}:0," for n in range(index))
        script = start + choices + confirm + ",390:10,396:0"
        if index == 5:
            # Wrap left and confirm with a single display period of Start.
            script = "91:0:1,94:0:0,98:4,102:0,121:0:1,122:0:0,140:20,144:0,390:10,396:0"
        name = f"mission{index + 1}"
        ram, rgb, _ = play(name, 1500, script)
        require(read(ram, 0xC31E, 2) == index and read(ram, 0xC320, 2) == 0, name + " wrong area")
        first = read(p1, 0x8ED3C + 4 * index)
        require(read(ram, 0x1344 + 0x72) == first + 22, name + " wrong director record")
        require(read(ram, 0x1494) not in (0, 0x214A), name + " player slot inactive")
        require(rgb not in scenes and rgb != portraits, name + " missing unique opening")
        scenes.add(rgb)
        print(f"PASS  Mission {index + 1} opening through period 1500, first area at P1 ${first:06X}")
        if index == 0:
            idle, _, _ = play("idle", 990, script)
            moving, _, _ = play("right", 990, script + ",900:8")
            require(read(moving, 0x14D0) > read(idle, 0x14D0), "right input did not move player 1")
            play("combat", 1350, script + ",900:18,1000:38,1008:18,1150:0")
            print("PASS  Mission 1 movement, shoot and jump input after landing")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--probe", type=Path, default=DEFAULT_PROBE)
    parser.add_argument("--roms", type=Path, default=ROOT / "ROM" / "extracted")
    parser.add_argument("--title-reference", type=Path, help="Directory from capture_title_reference.py")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(dir=BUILD) as temp:
        check(args.probe.resolve(), args.roms.resolve(), Path(temp), args.title_reference)
