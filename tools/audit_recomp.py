#!/usr/bin/env python3
"""Verify ROM identity and translated routine fingerprints without distributing ROM bytes."""
import argparse
import hashlib
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXPECTED_P1 = "284c415001ec89f06c004102b5b395beb20730318acd17c5b956df4c66924d48"
EXPECTED_P2 = "90a3e654bf3e7ba3734cf7a77a412026c91d7508314a030fe0609113e6833fac"
EXPECTED_M1 = "04507f3c2cbe1bd85eb7e9eda12cb61d6e6bf06e6e4442462564ee85665e4190"
from recomp_registry import spans

P2_ROUTINES = spans("P2.code")
P2_DATA_RANGES = spans("P2.data")
ROUTINES = spans("P1.code")
DATA_RANGES = spans("P1.data")
M1_ROUTINES = spans("M1.code")
M1_DATA_RANGES = spans("M1.data")

def audit_mame_archive(path: Path) -> None:
    with zipfile.ZipFile(path) as archive:
        raw = archive.read("241-p1.p1")
    if len(raw) % 2:
        raise ValueError("MAME P1 ROM has an invalid length")
    big_endian = bytearray(len(raw))
    big_endian[0::2], big_endian[1::2] = raw[1::2], raw[0::2]
    if hashlib.sha256(big_endian).hexdigest() != EXPECTED_P1:
        raise ValueError("MAME archive P1 does not match the audited extracted ROM")


def audit(path: Path) -> None:
    p1 = path.read_bytes()
    actual = hashlib.sha256(p1).hexdigest()
    if actual != EXPECTED_P1:
        raise ValueError(f"Unsupported big-endian P1 SHA-256: {actual}")
    for name, (offset, length, expected) in (ROUTINES | DATA_RANGES).items():
        actual = hashlib.sha256(p1[offset:offset + length]).hexdigest()
        if actual != expected: raise ValueError(f"{name} fingerprint mismatch")
        print(f"{name}: P1 0x{offset:06X}, {length} bytes, SHA-256 {actual}")
    print("P1 identity and translated ranges verified")


def audit_p2(path: Path) -> None:
    p2 = path.read_bytes()
    if hashlib.sha256(p2).hexdigest() != EXPECTED_P2:
        raise ValueError("Unsupported big-endian P2 SHA-256")
    for name, (offset, length, expected) in (P2_ROUTINES | P2_DATA_RANGES).items():
        actual = hashlib.sha256(p2[offset:offset + length]).hexdigest()
        if actual != expected: raise ValueError(f"{name} fingerprint mismatch")
        print(f"{name}: P2 0x{offset:06X}, {length} bytes, SHA-256 {actual}")
    print("P2 identity and translated ranges verified")


def audit_m1(path: Path) -> None:
    m1 = path.read_bytes()
    if hashlib.sha256(m1).hexdigest() != EXPECTED_M1:
        raise ValueError("Unsupported M1 SHA-256")
    for name, (offset, length, expected) in (M1_ROUTINES | M1_DATA_RANGES).items():
        actual = hashlib.sha256(m1[offset:offset + length]).hexdigest()
        if actual != expected: raise ValueError(f"{name} fingerprint mismatch")
        print(f"{name}: M1 0x{offset:05X}, {length} bytes, SHA-256 {actual}")
    print("M1 identity and translated ranges verified")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--p1", type=Path, default=ROOT / "ROM" / "extracted" / "241-p1.be.bin")
    parser.add_argument("--p2", type=Path, default=ROOT / "ROM" / "extracted" / "241-p2.be.bin")
    parser.add_argument("--m1", type=Path, default=ROOT / "ROM" / "extracted" / "241-m1.m1")
    args = parser.parse_args()
    try:
        audit(args.p1)
        audit_p2(args.p2)
        audit_m1(args.m1)
    except (OSError, ValueError) as error:
        parser.exit(1, f"Audit failed: {error}\n")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
