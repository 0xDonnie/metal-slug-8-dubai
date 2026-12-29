"""Cross-check the portable dispatch table against the single metadata registry."""
import argparse
import json
from pathlib import Path
import subprocess

from dev_workspace import ROOT, atomic, lease, protect
from recomp_registry import PATH, NATIVE_HANDLERS, RECORDS


def compare(probe, sync=False):
    handlers = {int(x, 16) for x in subprocess.check_output([probe, "native-handlers"], timeout=15).splitlines()}
    missing = sorted(handlers - NATIVE_HANDLERS.keys())
    stale = sorted(NATIVE_HANDLERS.keys() - handlers)
    if stale:
        raise ValueError("Census entries absent from native dispatch: " + ", ".join(map(hex, stale)))
    if missing and not sync:
        raise ValueError("Missing native labels (run check_registry.py --sync): " + ", ".join(map(hex, missing)))
    if missing:
        with lease():
            before = PATH.read_bytes()
            protect()
            rows = [json.dumps({"handler": f"{pc:06x}", "label": f"native_{pc:06x}"}) for pc in missing]
            if PATH.read_bytes() != before:
                raise RuntimeError("Registry changed during validation")
            atomic(PATH, before.rstrip() + b"\n" + ("\n".join(rows) + "\n").encode())
    print(f"Validated {len(RECORDS)} ROM records and {len(handlers)} native dispatch entries")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/recomp_probe.exe")
    parser.add_argument("--sync", action="store_true", help="append new labels only, preserving existing evidence")
    args = parser.parse_args()
    compare(args.probe, args.sync)
