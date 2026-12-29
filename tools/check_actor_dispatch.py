#!/usr/bin/env python3
"""Compare native actor handler dispatches with silent MAME.

`reference_actor_dispatch.lua` samples frame-loop dispatches of the actors whose handlers are given
with `--handlers`, in the attract sequence or (with `--replay`) a Mission 1 replay made with
`mission1_capture.py replay --trace-actor-dispatch HANDLERS`. `recomp_probe actordispatch` runs
`dispatch_native_actor_in_work_ram` from each entry image.

Compared: all 65,536 work-RAM bytes after control returns to the frame loop at 0x002472 (including the
LSPC render buffer the animation VM fills), except call-frame scratch below the dispatch SP and bytes
written between an interrupt-vector fetch and its rte; the resume A6; and that no LSPC register is
written outside interrupts. With `--terrain-scratch`, the terrain solver scratch that the native collision
entry does not reproduce (`check_terrain_entry.DEAD_SCRATCH`, shown dead by its liveness mode) is also excluded.
With `--allow-rejected`, dispatches the native translation declines (untranslated paths; RAM unchanged) are
counted instead of failing the check. `--segment` reaches each sampled actor via the previous actor's
link and stops at the recorded successor, checking the bounded scheduler composition.
"""
import argparse
import json
import os
from pathlib import Path
import subprocess
import tempfile

from audit_recomp import ROOT, audit
from mission1_capture import DEFAULT_MAME, DEFAULT_ROMS
from reference_environment import clean_reference_environment
from check_terrain_entry import DEAD_SCRATCH

STACK_SCRATCH = 0x400


def split(field):
    return [] if field == "-" else field.split(";")


def capture(args, temp):
    command = [str(args.mame.resolve()), "mslug2", "-noreadconfig", "-rompath", str(args.rompath.resolve()),
               "-cfg_directory", str(temp / "cfg"), "-nvram_directory", str(temp / "nvram"), "-nonvram_save",
               "-snapshot_directory", str(temp / "snap"), "-video", "none", "-sound", "none", "-skip_gameinfo",
               "-nothrottle", "-seconds_to_run", str(args.seconds), "-autoboot_script",
               str(ROOT / "tools/reference_actor_dispatch.lua"), "-autoboot_delay", "0"]
    env = clean_reference_environment()
    env["MSLUG_DISPATCH_HANDLERS"] = args.handlers
    if args.entries:
        env["MSLUG_DISPATCH_ENTRIES"] = args.entries
    if args.word:
        env["MSLUG_DISPATCH_WORD"] = args.word
    env["MSLUG_DISPATCH_EVERY"] = str(args.every)
    env["MSLUG_DISPATCH_LIMIT"] = str(args.limit)
    env["MSLUG_DISPATCH_SPECIAL_LIMIT"] = str(args.special_limit)
    run = subprocess.run(command, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                         timeout=1800, check=True)
    (ROOT / "build/actor_dispatch.txt").write_text(run.stdout, encoding="utf-8")
    return [line.split()[1:] for line in run.stdout.splitlines() if line.startswith("REFERENCE_ACTOR_DISPATCH ")]


def replay_rows(replay):
    replay = replay.resolve()
    alignment = json.loads((replay / "comparison.json").read_text(encoding="utf-8"))
    if (alignment["first_mismatch_frame"] is not None or alignment["compared_frames"] < alignment["recorded_frames"] or
            alignment.get("screenshot_mismatches") or alignment.get("shared_screenshots", 0) < 1):
        raise ValueError("Replay diverged from recording")
    manifest = json.loads((replay / "manifest.json").read_text(encoding="utf-8"))
    if not manifest.get("trace_actor_dispatch"):
        raise ValueError("Replay was not made with --trace-actor-dispatch")
    lines = (replay / "mame.log").read_text(encoding="utf-8").splitlines()
    return [line.split()[1:] for line in lines if line.startswith("REFERENCE_ACTOR_DISPATCH ")]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mame", type=Path, default=DEFAULT_MAME)
    parser.add_argument("--rompath", type=Path, default=DEFAULT_ROMS)
    parser.add_argument("--seconds", type=int, default=90)
    parser.add_argument("--handlers", default="be184,be1e6", help="comma-separated hex handler addresses")
    parser.add_argument("--entries", default="be184", help="handlers always sampled (entry points)")
    parser.add_argument("--word", default="6e:c8", help="also always sample when the word at A6+offset >= value")
    parser.add_argument("--every", type=int, default=97, help="take every Nth ordinary dispatch")
    parser.add_argument("--limit", type=int, default=30, help="ordinary dispatches to take")
    parser.add_argument("--special-limit", type=int, default=50, help="preferred dispatches to take")
    parser.add_argument("--terrain-scratch", action="store_true", help="exclude the dead terrain solver scratch")
    parser.add_argument("--allow-rejected", action="store_true", help="count declined dispatches instead of failing")
    parser.add_argument("--only", help="check only these comma-separated hex handlers of the replay")
    parser.add_argument("--segment", action="store_true", help="check one actor through the native scheduler continuation")
    parser.add_argument("--replay", type=Path, help="read samples from a Mission 1 replay made with --trace-actor-dispatch")
    args = parser.parse_args()
    p1 = ROOT / "ROM/extracted/241-p1.be.bin"
    p2 = ROOT / "ROM/extracted/241-p2.be.bin"
    audit(p1)
    probe = ROOT / "build/Release/recomp_probe.exe"
    handlers = {}
    rejected = {}
    totals = {"lspc": 0, "special": 0, "changed": 0, "interrupted": 0, "foreign": 0, "foreign_diffs": 0, "buffer": 0}
    with tempfile.TemporaryDirectory(prefix="mslug2_dispatch_") as directory:
        temp = Path(directory)
        rows = replay_rows(args.replay) if args.replay else capture(args, temp)
        if args.only:
            wanted = {int(h, 16) for h in args.only.split(",")}
            rows = [row for row in rows if len(row) == 12 and int(row[3], 16) in wanted]
        if not rows:
            raise ValueError("No dispatches were sampled")
        # Single dispatches run in one batched probe call; segments keep one call each.
        batch = {}
        if not args.segment:
            listing = []
            for k, row in enumerate(rows):
                if len(row) != 12:
                    raise ValueError(f"Malformed sample with {len(row)} fields")
                (temp / f"in{k}.bin").write_bytes(bytes.fromhex(row[10]))
                listing.append(f"{temp / f'in{k}.bin'} {row[2]} {row[6]} {temp / f'out{k}.bin'}")
            (temp / "batch.txt").write_text("\n".join(listing) + "\n", encoding="utf-8")
            run = subprocess.run([str(probe), "actordispatchbatch", str(p1), str(p2), str(temp / "batch.txt")],
                                 text=True, capture_output=True)
            if run.returncode != 0:
                raise ValueError(f"recomp_probe actordispatchbatch failed: {run.stderr.strip()}")
            for line in run.stdout.splitlines():
                k, status, resume_a6, lspc = line.split()
                batch[int(k)] = (int(status), resume_a6, lspc)
        for k, row in enumerate(rows):
            if len(row) != 12:
                raise ValueError(f"Malformed sample with {len(row)} fields")
            index, sp, a6, handler, resume, special, bios, writes, vectors, foreign, before_hex, after_hex = row
            # LSPC register writes made by the handler itself (outside interrupts), in program order.
            reference_lspc = [(int(e.split(":")[0], 16), int(e.split(":")[1], 16)) for e in split(writes)
                              if e.split(":")[3] == "m"]
            if any(e.split(":")[2] != "ffff" for e in split(writes) if e.split(":")[3] == "m"):
                raise ValueError(f"Sample {index}: the handler made a byte write to an LSPC register")
            before = bytes.fromhex(before_hex)
            after = bytearray.fromhex(after_hex)
            ram_in, ram_out = temp / "in.bin", temp / "out.bin"
            ram_in.write_bytes(before)
            if args.segment:
                actor = int(a6, 16) - 0x100000
                resume_offset = int(resume, 16) - 0x100000
                if not 0 <= actor <= 65520 or not 0 <= resume_offset <= 65520:
                    raise ValueError(f"Sample {index}: actor or resume outside work RAM")
                previous = int.from_bytes(before[actor+4:actor+8], "big")
                next_actor = int.from_bytes(after[resume_offset+8:resume_offset+12], "big")
                previous_offset = previous - 0x100000
                if not 0 <= previous_offset <= 65520 or int.from_bytes(before[previous_offset+8:previous_offset+12], "big") != int(a6, 16):
                    raise ValueError(f"Sample {index}: previous actor does not link to dispatch")
                if next_actor == int(a6, 16) or not 0x100000 <= next_actor <= 0x10fff0:
                    raise ValueError(f"Sample {index}: invalid or self-repeating segment boundary")
                cmd = [str(probe), "actorsegment", str(ram_in), str(p1), str(p2), f"{previous:x}", f"{next_actor:x}", bios, str(ram_out)]
            if args.segment:
                run = subprocess.run(cmd, text=True, capture_output=True)
            else:
                status, resume_a6, lspc = batch[k]
                run = subprocess.CompletedProcess([], status, f"{resume_a6} {lspc}", "")
                ram_out = temp / f"out{k}.bin"
            if run.returncode == 2:
                raise ValueError(f"Sample {index}: handler {handler} has no native translation")
            if run.returncode != 0:
                if args.allow_rejected:
                    rejected[handler] = rejected.get(handler, 0) + 1
                    continue
                raise ValueError(f"Sample {index} (handler {handler}, A6 {a6}): native routine rejected the entry image")
            if int(run.stdout.split()[0], 16) != int(resume, 16):
                raise ValueError(f"Sample {index}: resume A6 native {run.stdout.split()[0]} reference {resume}")
            native_lspc = [(int(e.split(":")[0], 16), int(e.split(":")[1], 16)) for e in split(run.stdout.split()[1])]
            if native_lspc != reference_lspc:
                first = next((i for i, (n, r) in enumerate(zip(native_lspc, reference_lspc)) if n != r),
                             min(len(native_lspc), len(reference_lspc)))
                raise ValueError(f"Sample {index} (handler {handler}): LSPC writes differ at {first} "
                                 f"(native {len(native_lspc)}, reference {len(reference_lspc)}): "
                                 f"n={native_lspc[first:first + 3]} r={reference_lspc[first:first + 3]}")
            totals["lspc"] += len(native_lspc)
            native = bytearray(ram_out.read_bytes())
            excluded = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            stack = int(sp, 16) - 0x100000
            excluded |= set(range(max(0, stack - STACK_SCRATCH), stack))
            if args.terrain_scratch:
                excluded |= {a - 0x100000 for a in DEAD_SCRATCH}
            foreign_only = {int(entry.split(":")[0], 16) - 0x100000 for entry in split(foreign)}
            foreign_only = {a for a in foreign_only if a >= stack or a < stack - STACK_SCRATCH}
            totals["foreign"] += len(foreign_only)
            totals["foreign_diffs"] += sum(native[a] != after[a] for a in foreign_only)
            for address in excluded:
                native[address] = after[address] = 0
            if native != after:
                diffs = [i for i in range(len(after)) if native[i] != after[i]]
                detail = ", ".join(f"{0x100000 + i:06x} n={native[i]:02x} r={after[i]:02x}" for i in diffs[:8])
                raise ValueError(f"Sample {index} (handler {handler}, A6 {a6}): {len(diffs)} work-RAM bytes differ: {detail}")
            handlers[handler] = handlers.get(handler, 0) + 1
            totals["special"] += special == "1"
            totals["interrupted"] += bool(split(vectors))
            changed = [i for i in range(len(after)) if before[i] != after[i]]
            totals["changed"] += len(changed)
            totals["buffer"] += sum(0x1000 <= i < 0x3000 for i in changed)
    compared = sum(handlers.values())
    if not compared:
        raise ValueError("No sampled dispatch was accepted by the native translation")
    if rejected:
        print("Declined (untranslated paths, RAM unchanged): " + ", ".join(f"{h}: {c}" for h, c in sorted(rejected.items())))
    print(f"PASS: {compared} actor {'segments' if args.segment else 'dispatches'} (" + ", ".join(f"{h}: {c}" for h, c in sorted(handlers.items())) +
          f"; {totals['special']} preferred) matched complete work RAM and the resume A6 "
          f"({totals['changed']} changed bytes in total) and {totals['lspc']} LSPC register writes")
    print(f"{totals['interrupted']} samples were interrupted: {totals['foreign']} work-RAM bytes written by interrupt "
          f"code ({totals['foreign_diffs']} differing) were excluded")


if __name__ == "__main__":
    main()
