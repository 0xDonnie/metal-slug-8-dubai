#!/usr/bin/env python3
"""Capture MAME display references (VRAM, palette, register writes, pixels) for the native renderer.

Replays a recorded Mission 1 session silently in MAME with tools/reference_display.lua and writes a disposable
directory under build/display_reference/. Kinds of capture (all but --inject can share one run):
  --frames 3600,4200-4203     complete display periods of the replay, by MAME frame number
  --boundary N --count M      the dev start state at root wait boundary N (work RAM, VRAM, palettes, host bytes), the
                              M display periods after it, and the lockstep inputs of the native frames that cover them
  --states 900,1000           only the start states at these boundaries
  --default-start 1000        one start state, also copied to build/mission1_start.bin, where MSlug2 looks for it
  --inject                    synthetic VRAM and palette scenes that exercise display features Mission 1 does not use
The recording is only read. Nothing captured here may be committed.
"""
import argparse
import json
import os
from pathlib import Path
import random
import struct
import subprocess

from audit_recomp import ROOT
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS, check_roms, sha, validate_capture_identity
from reference_environment import clean_reference_environment

OUTPUT = ROOT / "build/display_reference"
DEFAULT_START = ROOT / "build/mission1_start.bin"
INJECT_FIRST_FRAME = 2001
VRAM_WORDS, SCENE_COUNT = 0x8800, 24


def random_scene(seed):
    """VRAM and palette words for one synthetic scene. Each scene leans on a different group of features."""
    rng = random.Random(seed)
    vram, palette = [0] * VRAM_WORDS, [rng.randrange(0x10000) for _ in range(0x1000)]
    kind = seed % 6
    for sprite in range(384):
        for row in range(32):
            attr = rng.randrange(256) << 8 | rng.choice((0, 0, 0x10, 0x20, 0x30, 0x40)) | rng.randrange(4)
            if kind == 3:
                attr |= rng.choice((0, 4, 8, 12))  # auto-animation
            vram[sprite * 64 + row * 2] = rng.randrange(0x10000)
            vram[sprite * 64 + row * 2 + 1] = attr
    sprites = {0: 381, 1: 381, 2: 381, 3: 200, 4: 381, 5: 120}[kind]
    for sprite in range(sprites):
        if kind == 2:                             # crowded lines: the 96-sprite limit
            y, rows = rng.choice((32, 40, 60)), rng.choice((2, 3, 5))
        elif kind == 4:                           # heights beyond 32 tiles: the shrunk column repeats and mirrors
            y, rows = rng.randrange(512), rng.choice((0x20, 0x21, 0x21, 0x30, 0x3F))
        else:
            y, rows = rng.randrange(512), rng.choice((0, 1, 2, 4, 8, 15, 16, 32))
        full = kind == 0
        shrink = 0x0FFF if full else rng.randrange(16) << 8 | rng.choice((0xFF, rng.randrange(256), rng.randrange(256)))
        sticky = 0x40 if sprite and rng.random() < (0.5 if kind != 5 else 0.85) else 0
        vram[0x8000 + sprite] = shrink
        vram[0x8200 + sprite] = ((496 - y) & 0x1FF) << 7 | sticky | rows
        vram[0x8400 + sprite] = rng.randrange(512) << 7 | rng.randrange(128)
    for cell in range(0x500):
        if rng.random() < 0.3:
            vram[0x7000 + cell] = rng.randrange(0x10000)
    return struct.pack(f">{VRAM_WORDS + 0x1000}H", *vram, *palette)


def newest_session():
    found = [p.parent for p in (ROOT / "build/mission1_recordings").glob("mission1_*/mission1.inp")]
    if not found:
        raise FileNotFoundError("No Mission 1 recording under build/mission1_recordings; pass --session")
    return max(found, key=lambda p: p.name)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name", help="name of the capture directory under build/display_reference/")
    parser.add_argument("--session", type=Path, help="recording directory holding mission1.inp (default: the newest)")
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--frames", default="", help="MAME frames whose display period to capture")
    parser.add_argument("--boundary", type=int, help="root wait boundary of the dev start state")
    parser.add_argument("--count", type=int, default=0, help="display periods to capture after --boundary")
    parser.add_argument("--states", default="", help="root wait boundaries whose start state to dump")
    parser.add_argument("--default-start", type=int, help="boundary of the start state MSlug2 loads by default")
    parser.add_argument("--inject", action="store_true", help="capture synthetic scenes instead of game frames")
    args = parser.parse_args()
    states = sorted({int(n) for n in args.states.split(",") if n} |
                    {n for n in (args.boundary, args.default_start) if n is not None})
    if args.inject and (args.frames or states):
        parser.error("--inject replaces display memory; capture game frames in a separate run")
    if not (args.inject or args.frames or states):
        parser.error("nothing to capture")
    session, roms, mame = (args.session or newest_session()).resolve(), args.rompath.resolve(), args.mame.resolve()
    (ROOT / "build").mkdir(exist_ok=True)
    identity = check_roms(roms)
    identity["mame_exe_sha256"] = sha(mame)
    validate_capture_identity(json.loads((session / "metadata.json").read_text(encoding="utf-8")), identity, session)
    out = OUTPUT / args.name
    if out.exists():
        raise FileExistsError(f"Capture already exists: {out}")
    for name in ("cfg", "nvram", "states", "snapshots", "home"):
        (out / name).mkdir(parents=True)
    env = clean_reference_environment()
    env.update(MSLUG_DISPLAY_DIR=out.as_posix(), MSLUG_DISPLAY_FRAMES=args.frames, MSLUG_DISPLAY_INJECT="",
               MSLUG_DISPLAY_STATES=",".join(map(str, states)))
    for key in ("MSLUG_DISPLAY_BOUNDARY", "MSLUG_DISPLAY_BOUNDARY_FRAMES", "MSLUG_FRAME_LOCKSTEP_SCRIPT"):
        env.pop(key, None)
    if args.inject:
        for k in range(SCENE_COUNT):
            (out / f"scene_{INJECT_FIRST_FRAME + k}.bin").write_bytes(random_scene(k))
        env.update(MSLUG_DISPLAY_INJECT=out.as_posix(),
                   MSLUG_DISPLAY_FRAMES=f"{INJECT_FIRST_FRAME}-{INJECT_FIRST_FRAME + SCENE_COUNT - 1}")
    if args.boundary is not None:
        # The lockstep trace of the same run supplies the external inputs of the native frames.
        env.update(MSLUG_DISPLAY_BOUNDARY=str(args.boundary), MSLUG_DISPLAY_BOUNDARY_FRAMES=str(args.count),
                   MSLUG_FRAME_LOCKSTEP_SCRIPT=str(ROOT / "tools/reference_frame_lockstep.lua"),
                   MSLUG_LOCKSTEP_START=str(args.boundary), MSLUG_LOCKSTEP_COUNT=str(args.count // 2 + 2))
    command = [str(mame), "mslug2", "-noreadconfig", "-rompath", str(roms), "-cfg_directory", str(out / "cfg"),
               "-nvram_directory", str(out / "nvram"), "-state_directory", str(out / "states"),
               "-homepath", str(out / "home"), "-nonvram_save", "-noautosave", "-input_directory", str(session),
               "-snapshot_directory", str(out / "snapshots"), "-sound", "none", "-video", "none", "-nothrottle",
               "-skip_gameinfo", "-autoboot_script", str(ROOT / "tools/reference_display.lua"), "-autoboot_delay", "0",
               "-playback", "mission1.inp", "-exit_after_playback"]
    with (out / "mame.log").open("w", encoding="utf-8") as log:
        result = subprocess.run(command, cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=1800)
    text = (out / "mame.log").read_text(encoding="utf-8", errors="replace")
    if result.returncode or "DISPLAY_CAPTURE_DONE" not in text or "DISPLAY_CAPTURE_ERROR" in text:
        raise RuntimeError(f"MAME capture did not finish (exit {result.returncode}); inspect {out / 'mame.log'}")
    for n in states:
        # Dev start state (include/mslug2/runtime/start_state.h): work RAM, three BIOS bytes and a zero, display state.
        start = (out / f"ram_{n}.bin").read_bytes() + b"\0" + (out / f"state_b{n}.bin").read_bytes()
        (out / f"start_{n}.bin").write_bytes(start)
        print(f"Start state: {out / f'start_{n}.bin'}")
        if n == args.default_start:
            DEFAULT_START.write_bytes(start)
            print(f"Default start state: {DEFAULT_START}")
    print(f"Captured {len(list(out.glob('pixels_*.bin')))} display periods in {out}")


if __name__ == "__main__":
    main()
