#!/usr/bin/env python3
"""Whole-frame lockstep check (docs/runtime-plan.md, M1).

Reads the LOCKSTEP boundaries of a replay captured with --trace-frame-lockstep START:COUNT and runs native
frames with `recomp_probe frame`:
  * single steps: from every boundary n to n+1, each from MAME's RAM at n;
  * a chained run: from the first boundary, native frames feed each other for as long as they match.
Complete work RAM is compared, except the stack band (call-frame scratch below the frame loop's stack) and,
with --terrain-scratch, the terrain solver's dead scratch bytes.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import shutil
import subprocess
import tempfile

from audit_recomp import ROOT, audit, audit_p2
from check_actor_dispatch import DEAD_SCRATCH

STACK_BAND = range(0x10EE00 - 0x100000, 0x10F400 - 0x100000)


def boundaries(replay):
    rows = {}
    with (replay / "mame.log").open(encoding="utf-8", errors="replace") as log:
        for line in log:
            if not line.startswith("LOCKSTEP "):
                continue
            n, irqs, ports, late, bios, ram = line.split()[1:7]
            rows[int(n)] = {"irqs": irqs, "ports": ports, "late": late, "bios": bios, "ram": bytes.fromhex(ram)}
    return rows


def frame_block(interval, bios):
    """Probe input block for the frame that ends at `interval` (its record holds what happened during it)."""
    # A frame may have no interrupt during its wait: one that arrived after the previous scene hand-off already set
    # the flag, and the runner's first poll ends the wait.
    irqs = [] if interval["irqs"] == "-" else interval["irqs"].split("/")
    lines = []
    for record in irqs:
        where, d2, d5, bank, sp, mode, timers, sound, bios_writes, a6, pc = record.split("|")
        sound_byte = sound.split(";")[0] if sound != "-" else "00"
        c, t, i = timers.split(".")
        writes = "-" if bios_writes == "-" else " ".join(bios_writes.split(";"))
        if where.split("@", 1)[0] == "a" and int(pc, 16) in (0x2468, 0x246E, 0x2470, 0x2476):
            where = "b" + ("@" + where.split("@", 1)[1] if "@" in where else "")
        lines.append(f"irq {where} {a6} {pc} {d2} {int(d5, 16) & 0xFF:x} {sound_byte} {mode if mode != '-' else '0'} "
                     f"{c} {t} {i}\nbios {writes}\n")
    ports = interval["ports"].split(".")
    return "".join(lines) + f"ports {' '.join(ports)}\nactor {bios}\nlate {interval['late']}\n", None


def masked_diff(native, reference, terrain_scratch):
    excluded = set(STACK_BAND)
    if terrain_scratch:
        excluded |= {a - 0x100000 for a in DEAD_SCRATCH}
    return [a for a in range(0x10000) if a not in excluded and native[a] != reference[a]]


def describe(diff):
    if not diff:
        return "match"
    spans, start, prev = [], diff[0], diff[0]
    for a in diff[1:] + [None]:
        if a is None or a != prev + 1:
            spans.append(f"{0x100000 + start:06x}" + (f"..{0x100000 + prev:06x}" if prev != start else ""))
            if a is not None:
                start = a
        if a is not None:
            prev = a
    return f"{len(diff)} bytes differ: " + ", ".join(spans[:8]) + (" ..." if len(spans) > 8 else "")


def run_probe(probe, p1, p2, ram, blocks, temp):
    ram_in, inputs, ram_out = temp / "in.bin", temp / "inputs.txt", temp / "out.bin"
    ram_in.write_bytes(ram)
    inputs.write_text("".join(blocks), encoding="utf-8")
    if ram_out.exists():
        ram_out.unlink()
    run = subprocess.run([str(probe), "frame", str(ram_in), str(p1), str(p2), str(inputs), str(ram_out)],
                         capture_output=True, text=True)
    if run.returncode != 0:
        raise RuntimeError(f"recomp_probe frame failed: {run.stderr.strip()}")
    frames = ram_out.read_bytes() if ram_out.exists() else b""
    return run.stdout.splitlines(), [frames[k:k + 0x10000] for k in range(0, len(frames), 0x10000)]


def compare_wait(waits, n, line, following):
    """Compare the registers the native frame leaves for the wait with those the next interrupt found there."""
    if " wait " not in line or not following or not following["irqs"].startswith("w|"):
        return
    recorded = [int(value, 16) for value in following["irqs"].split("|")[1:3]]
    for name, native, original in zip(("D2.w", "D5.b"), line.split()[-2:], (recorded[0] & 0xFFFF, recorded[1] & 0xFF)):
        count = waits.setdefault(name, [0, [], 0])
        if native == "-":
            count[2] += 1
        elif int(native, 16) == original:
            count[0] += 1
        else:
            count[1].append(n)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("replay", type=Path)
    parser.add_argument("--terrain-scratch", action="store_true", help="ignore the terrain solver's dead scratch bytes")
    parser.add_argument("--chain-only", action="store_true")
    parser.add_argument("--segments", action="store_true",
                        help="chain native frames, restarting from MAME's state after each stop; report every run")
    args = parser.parse_args()
    p1, p2 = ROOT / "ROM/extracted/241-p1.be.bin", ROOT / "ROM/extracted/241-p2.be.bin"
    audit(p1)
    audit_p2(p2)
    probe = (ROOT / "build/Release/recomp_probe.exe").resolve()
    rows = boundaries(args.replay.resolve())
    if len(rows) < 2:
        raise ValueError("Need at least two LOCKSTEP boundaries")
    order = sorted(rows)
    with tempfile.TemporaryDirectory() as directory:
        temp = Path(directory)
        if not args.chain_only:
            matched, unsupported, failures, waits = 0, 0, {}, {}

            def step(n):
                block, why = frame_block(rows[n + 1], rows[n]["bios"])
                if block is None:
                    return n, why, None, None
                own = temp / f"step_{n}"
                own.mkdir()
                lines, frames = run_probe(probe, p1, p2, rows[n]["ram"], [block], own)
                shutil.rmtree(own)
                return n, None, lines, frames

            with ThreadPoolExecutor(3) as pool:
                steps = list(pool.map(step, [n for n in order[:-1] if n + 1 in rows]))
            for n, why, lines, frames in steps:
                if why:
                    unsupported += 1
                    failures.setdefault(why, []).append(n)
                    continue
                if lines:
                    compare_wait(waits, n, lines[-1], rows.get(n + 2))
                if not frames:
                    failures.setdefault(lines[0] if lines else "no output", []).append(n)
                    continue
                result = describe(masked_diff(frames[0], rows[n + 1]["ram"], args.terrain_scratch))
                if result == "match":
                    matched += 1
                else:
                    failures.setdefault(result if len(failures) < 40 else "other differences", []).append(n)
            total = len([n for n in order[:-1] if n + 1 in rows])
            print(f"Single steps: {matched}/{total} frames matched complete work RAM ({unsupported} unsupported)")
            for reason, frames in sorted(failures.items(), key=lambda kv: -len(kv[1]))[:20]:
                print(f"  {len(frames):4d} x {reason}  (first at boundary {frames[0]})")
            for name, (same, different, unknown) in waits.items():
                print(f"Wait {name}: {same} of {same + len(different)} interrupts in the wait found the native value"
                      + (f"; first others at boundaries {different[:6]}" if different else "")
                      + (f"; {unknown} not known natively" if unknown else ""))
        if args.segments:
            runs, stops, start = [], [], order[0]
            while start < order[-1]:
                blocks = []
                for n in range(start, order[-1]):
                    block, why = frame_block(rows[n + 1], rows[n]["bios"])
                    if block is None:
                        break
                    blocks.append(block)
                if not blocks:
                    stops.append(f"{start}: unsupported frame")
                    start += 1
                    continue
                lines, frames = run_probe(probe, p1, p2, rows[start]["ram"], blocks, temp)
                length = 0
                for k, frame in enumerate(frames):
                    if describe(masked_diff(frame, rows[start + k + 1]["ram"], args.terrain_scratch)) != "match":
                        stops.append(f"{start + k}: RAM differs")
                        break
                    length += 1
                else:
                    if len(frames) < len(blocks):
                        stops.append(f"{start + len(frames)}: {lines[-1] if lines else '?'}")
                runs.append((start, length))
                start = start + length + 1
            total = sum(length for _, length in runs)
            longest = max(runs, key=lambda r: r[1])
            print(f"Segments: {total} of {order[-1] - order[0]} frames ran natively in {len(runs)} runs; "
                  f"longest {longest[1]} frames from boundary {longest[0]}")
            for stop in stops[:25]:
                print(f"  stop at {stop}")
            return
        # Chained run from the first boundary.
        blocks, why_stop = [], None
        for n in order[:-1]:
            if n + 1 not in rows:
                why_stop = f"no boundary {n + 1}"
                break
            block, why = frame_block(rows[n + 1], rows[n]["bios"])
            if block is None:
                why_stop = f"boundary {n}: {why}"
                break
            blocks.append(block)
        lines, frames = run_probe(probe, p1, p2, rows[order[0]]["ram"], blocks, temp)
        consecutive = 0
        for k, frame in enumerate(frames):
            result = describe(masked_diff(frame, rows[order[0] + k + 1]["ram"], args.terrain_scratch))
            if result != "match":
                why_stop = f"boundary {order[0] + k} -> {order[0] + k + 1}: {result}"
                break
            consecutive += 1
        else:
            if len(frames) < len(blocks):
                why_stop = f"boundary {order[0] + len(frames)}: native frame stopped: {lines[-1] if lines else '?'}"
        print(f"Chained: {consecutive} consecutive native frames matched MAME from boundary {order[0]}"
              + (f"; stopped at {why_stop}" if why_stop else ""))


if __name__ == "__main__":
    main()
