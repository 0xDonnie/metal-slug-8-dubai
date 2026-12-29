#!/usr/bin/env python3
"""Check native stage descriptor decoding against the user's audited ROM."""
import argparse
from pathlib import Path
import struct
import subprocess
from audit_recomp import ROOT, audit


def main():
    p1_path = ROOT / "ROM/extracted/241-p1.be.bin"
    p2_path = ROOT / "ROM/extracted/241-p2.be.bin"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--probe", type=Path, default=ROOT / "build/Release/recomp_probe.exe")
    probe = parser.parse_args().probe
    audit(p1_path)
    p1 = p1_path.read_bytes()
    p2_size = p2_path.stat().st_size
    if not probe.is_file(): raise FileNotFoundError("Build Release to create recomp_probe.exe")
    for offset in (0x4e1d0, 0x4e1dc, 0x4e572, 0x531c6, 0x531d2, 0x531de, 0x531ea, 0x531f6):
        address, auxiliary, columns, rows = struct.unpack_from(">IIHH", p1, offset)
        expected = [address, auxiliary, columns, rows, address - 0x100000]
        output = subprocess.run([str(probe), "stage", str(p1_path), f"{offset:x}", f"{p2_size:x}"], check=True, capture_output=True, text=True).stdout.split()
        if [int(item, 16) for item in output] != expected: raise RuntimeError(f"Stage descriptor mismatch at {offset:x}")
    expected_entries = []
    offset = 0x4e226
    while True:
        slot = struct.unpack_from(">H", p1, offset)[0]
        if slot == 0xffff: break
        expected_entries.append(struct.unpack_from(">HHH", p1, offset))
        offset += 6
    output = subprocess.run([str(probe), "palettes", str(p1_path), "4e226"], check=True, capture_output=True, text=True).stdout.splitlines()
    actual = [tuple(int(item, 16) for item in line.split()) for line in output]
    if actual != expected_entries: raise RuntimeError("Palette table mismatch")
    print(f"PASS: 8 stage descriptors and {len(actual)} palette entries match P1")

if __name__ == "__main__":
    main()
