#!/usr/bin/env python3
"""Print how much of the target is matched.

    python tools/progress.py

A function counts as matched when it carries a `//@ XXXXXX` marker in any
`src/*.c` file or appears in tools/corpus.py.  Both a function-count and a
byte-count percentage are printed, because the current matched set is almost
all tiny leaves and the function count flatters it.
"""
from __future__ import annotations

import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import corpus


def sizes():
    out = {}
    for line in (ROOT / "config" / "functions.txt").read_text().splitlines():
        if line.startswith("#") or not line.strip():
            continue
        start, size = line.split()
        out[int(start, 16)] = int(size, 16)
    return out


def matched():
    addrs = {entry[0] for entry in corpus.CORPUS}
    for path in (ROOT / "src").glob("*.c"):
        for m in re.finditer(r"//@ ([0-9A-F]{6})", path.read_text(encoding="utf-8")):
            addrs.add(int(m.group(1), 16))
    return addrs


def main():
    size = sizes()
    hit = matched() & size.keys()
    funcs = 100.0 * len(hit) / len(size)
    bytes_hit = sum(size[a] for a in hit)
    total = sum(size.values())
    pct = 100.0 * bytes_hit / total
    print("functions  %d / %d  (%.2f%%)" % (len(hit), len(size), funcs))
    print("text bytes %d / %d  (%.2f%%)" % (bytes_hit, total, pct))
    return 0


if __name__ == "__main__":
    sys.exit(main())
