#!/usr/bin/env python3
"""
Metal Slug 2 (NGM-2410) ROM Extractor & Verifier
Extracts ROM chips from ROM/mslug2.zip into ROM/extracted/ (git-ignored)
and prepares big-endian 68000 program images for static decompilation analysis.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import sys
import zipfile
import zlib
from pathlib import Path

EXPECTED_ROMS = {
    "241-p1.p1": {"size": 1048576, "desc": "68000 Program ROM 1 (1 MB)"},
    "241-p2.sp2": {"size": 2097152, "desc": "68000 Program ROM 2 Banked (2 MB)"},
    "241-s1.s1": {"size": 131072, "desc": "Fix Layer 8x8 Tile ROM (128 KB)"},
    "241-c1.c1": {"size": 8388608, "desc": "Sprite Graphics ROM 1 (8 MB, Planes 0/1)"},
    "241-c2.c2": {"size": 8388608, "desc": "Sprite Graphics ROM 2 (8 MB, Planes 2/3)"},
    "241-c3.c3": {"size": 8388608, "desc": "Sprite Graphics ROM 3 (8 MB, Planes 0/1)"},
    "241-c4.c4": {"size": 8388608, "desc": "Sprite Graphics ROM 4 (8 MB, Planes 2/3)"},
    "241-m1.m1": {"size": 131072, "desc": "Z80 Sound Driver ROM (128 KB)"},
    "241-v1.v1": {"size": 4194304, "desc": "YM2610 ADPCM Sample ROM 1 (4 MB)"},
    "241-v2.v2": {"size": 4194304, "desc": "YM2610 ADPCM Sample ROM 2 (4 MB)"},
}


SYSTEM_FONT_CRC = 0xC2EA0CFD


def byteswap_16(data: bytes) -> bytes:
    """Convert Neo Geo word-swapped P-ROM bytes into big-endian 68000 byte order."""
    arr = bytearray(data)
    arr[0::2], arr[1::2] = arr[1::2], arr[0::2]
    return bytes(arr)


def extract_and_verify(zip_path: Path, out_dir: Path) -> int:
    if not zip_path.exists():
        print(f"[ERROR] ROM archive not found: {zip_path}", file=sys.stderr)
        return 1

    out_dir.mkdir(parents=True, exist_ok=True)
    print(f"[*] Inspecting {zip_path} ...")

    with zipfile.ZipFile(zip_path, "r") as zf:
        names = set(zf.namelist())
        print(f"    Found {len(names)} entries in archive.")

        missing = [rom for rom in EXPECTED_ROMS if rom not in names]
        if missing:
            print(f"[ERROR] Missing required ROM files: {', '.join(missing)}", file=sys.stderr)
            return 1

        print("\n" + "=" * 78)
        print(f"{'ROM File':<14} {'Size (Bytes)':>14} {'CRC32':>10}  {'Description'}")
        print("=" * 78)

        extracted_data: dict[str, bytes] = {}
        for rom_name, meta in EXPECTED_ROMS.items():
            raw = zf.read(rom_name)
            crc = zlib.crc32(raw) & 0xFFFFFFFF
            sha1 = hashlib.sha1(raw).hexdigest()
            size_ok = len(raw) == meta["size"]
            status = "OK" if size_ok else f"SIZE MISMATCH (expected {meta['size']})"
            print(f"{rom_name:<14} {len(raw):>14,d} 0x{crc:08X}  {meta['desc']} [{status}]")

            dest = out_dir / rom_name
            dest.write_bytes(raw)
            extracted_data[rom_name] = raw

        print("=" * 78)

        # Generate big-endian 68000 program binaries for static disassembly/decompilation
        p1_be = byteswap_16(extracted_data["241-p1.p1"])
        p2_be = byteswap_16(extracted_data["241-p2.sp2"])
        (out_dir / "241-p1.be.bin").write_bytes(p1_be)
        (out_dir / "241-p2.be.bin").write_bytes(p2_be)
        print(f"[+] Wrote big-endian 68k program images to {out_dir}")

        # Parse Neo Geo ROM header from big-endian P1
        # 0x122..0x139 contain 6-byte JMP.L (0x4EF9 <32-bit addr>) instructions
        sig = p1_be[0x100:0x107].decode("ascii", errors="replace")
        ngh_num = struct.unpack(">H", p1_be[0x108:0x10A])[0]
        prog_size = struct.unpack(">I", p1_be[0x10A:0x10E])[0]
        vblank_irq = struct.unpack(">I", p1_be[0x068:0x06C])[0]
        timer_irq = struct.unpack(">I", p1_be[0x064:0x068])[0]
        user_entry = struct.unpack(">I", p1_be[0x124:0x128])[0]
        player_start = struct.unpack(">I", p1_be[0x12A:0x12E])[0]
        demo_end = struct.unpack(">I", p1_be[0x130:0x134])[0]
        coin_sound = struct.unpack(">I", p1_be[0x136:0x13A])[0]

        print("\n[*] Neo Geo Program Header (241-p1.p1):")
        print(f"    Signature      : {sig!r}")
        print(f"    NGH Number     : 0x{ngh_num:04X} (Metal Slug 2)")
        print(f"    Program Size   : 0x{prog_size:08X} ({prog_size:,} bytes)")
        print(f"    VBlank IRQ     : 0x{vblank_irq:06X}")
        print(f"    Timer IRQ      : 0x{timer_irq:06X}")
        print(f"    USER Sub       : 0x{user_entry:06X}")
        print(f"    PLAYER_START   : 0x{player_start:06X}")
        print(f"    DEMO_END       : 0x{demo_end:06X}")
        print(f"    COIN_SOUND     : 0x{coin_sound:06X}")

    return 0


def extract_system_font(zip_path: Path, out_dir: Path) -> None:
    """The system ROM's text tiles, sfix.sfix of neogeo.zip. Only the hardware test at power-on shows them."""
    if not zip_path.exists():
        print(f"[*] No {zip_path}: the hardware test at power-on will show no text tiles. Everything else is complete.")
        return
    with zipfile.ZipFile(zip_path, "r") as zf:
        name = next((name for name in zf.namelist() if name.rsplit("/", 1)[-1] in ("sfix.sfix", "sfix.sfx")), None)
        data = zf.read(name) if name else b""
    if len(data) != 131072 or zlib.crc32(data) != SYSTEM_FONT_CRC:
        print(f"[ERROR] {zip_path} has no known sfix.sfix", file=sys.stderr)
        return
    (out_dir / "sfix.sfix").write_bytes(data)
    print(f"[+] Wrote the system ROM's text tiles to {out_dir / 'sfix.sfix'}")


def main() -> int:
    parser = argparse.ArgumentParser(description="Extract and verify Metal Slug 2 ROM files.")
    parser.add_argument(
        "--zip",
        type=Path,
        default=Path("ROM/mslug2.zip"),
        help="Path to mslug2.zip (default: ROM/mslug2.zip)",
    )
    parser.add_argument(
        "--out",
        type=Path,
        default=Path("ROM/extracted"),
        help="Output folder for extracted ROM files (default: ROM/extracted)",
    )
    parser.add_argument(
        "--system-zip",
        type=Path,
        default=Path("ROM/neogeo.zip"),
        help="Path to neogeo.zip, optional (default: ROM/neogeo.zip)",
    )
    args = parser.parse_args()
    result = extract_and_verify(args.zip, args.out)
    if result == 0:
        extract_system_font(args.system_zip, args.out)
    return result


if __name__ == "__main__":
    raise SystemExit(main())
