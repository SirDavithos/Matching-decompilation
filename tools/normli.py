#!/usr/bin/env python3
"""Rewrite GCC's `li $r,K` into the expansion the original assembler used.

GCC 3.3 emits `li` and lets the assembler pick the encoding.  The assembler
that built pkon expanded a non-negative 16-bit constant to `ori $r,$0,K`;
binutils 2.44 expands anything below 0x8000 to `addiu` instead.  Both are one
instruction, so only the word differs -- and the target has `ori` 38,014 times
against 3,796 `addiu` zero-based loads, all of them negative constants.

    python tools/normli.py in.s out.s
"""
import re
import sys

LI = re.compile(r"^(\s*)li\s+(\$[a-z0-9]+)\s*,\s*(-?(?:0[xX][0-9a-fA-F]+|\d+))\s*(?:#.*)?$")


def value(text):
    neg = text.startswith("-")
    digits = text[1:] if neg else text
    n = int(digits, 16) if digits[:2].lower() == "0x" else int(digits, 10)
    return -n if neg else n


def rewrite(text):
    out = []
    for line in text.splitlines(True):
        m = LI.match(line.rstrip("\r\n"))
        if m:
            indent, reg, imm = m.groups()
            n = value(imm)
            if 0 <= n <= 0xFFFF:
                out.append("%sori %s,$0,%d\n" % (indent, reg, n))
                continue
        out.append(line)
    return "".join(out)


def _selfcheck():
    assert rewrite("\tli\t$2,64\t\t\t# 0x40\n") == "\tori $2,$0,64\n"
    assert rewrite("\tli\t$2,-1\n") == "\tli\t$2,-1\n"
    assert rewrite("\tli\t$2,0x1234\n") == "\tori $2,$0,4660\n"
    assert rewrite("\tli\t$2,0x12345678\n") == "\tli\t$2,0x12345678\n"
    assert rewrite("\tlui\t$2,1\n") == "\tlui\t$2,1\n"


if __name__ == "__main__":
    _selfcheck()
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    text = open(sys.argv[1], encoding="utf-8").read()
    open(sys.argv[2], "w", encoding="utf-8", newline="\n").write(rewrite(text))
