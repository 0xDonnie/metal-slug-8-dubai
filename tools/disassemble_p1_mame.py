#!/usr/bin/env python3
"""Disassemble an audited P1 ROM range with MAME's standalone unidasm tool."""
import argparse
from pathlib import Path
import subprocess

from audit_recomp import ROOT, audit
from mission1_capture import DEFAULT_MAME


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("start",type=lambda s:int(s,0))
    parser.add_argument("length",type=lambda s:int(s,0))
    parser.add_argument("--unidasm",type=Path,default=DEFAULT_MAME.with_name("unidasm.exe"))
    args=parser.parse_args()
    if args.start<0 or args.length<2 or args.start+args.length>0x100000:
        raise ValueError("Range must lie within P1")
    rom=ROOT/"ROM/extracted/241-p1.be.bin"
    audit(rom)
    result=subprocess.run([str(args.unidasm.resolve()),str(rom),"-arch","m68000",
                           "-skip",hex(args.start),"-count",hex(args.length),"-basepc",hex(args.start)],
                          cwd=ROOT,text=True,capture_output=True,check=True,timeout=30)
    if not result.stdout.strip(): raise ValueError("Disassembler produced no output")
    output=ROOT/"build"/f"p1_disasm_{args.start:06x}_{args.length:x}.txt"
    output.write_text(result.stdout,encoding="utf-8")
    print(f"Wrote {output}")


if __name__=="__main__":
    main()
