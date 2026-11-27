#!/usr/bin/env python3
"""Byte comparison with a useful first-difference report.

    python tools/check.py expected.bin actual.bin [--words]
"""
from __future__ import annotations

import struct
import sys


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    a = open(argv[1], "rb").read()
    b = open(argv[2], "rb").read()
    show_words = "--words" in argv

    if len(a) != len(b):
        print("size differs: expected %d, got %d" % (len(a), len(b)))
    n = min(len(a), len(b))
    diffs = [i for i in range(n) if a[i] != b[i]]
    if not diffs:
        print("identical: %d bytes, sha256 %s" % (len(a), __import__("hashlib").sha256(a).hexdigest()))
        return 0 if len(a) == len(b) else 1

    print("%d of %d bytes differ (%.4f%%)" % (len(diffs), n, 100.0 * len(diffs) / n))
    if show_words:
        words = sorted({i & ~3 for i in diffs})
        print("%d of %d words differ" % (len(words), n // 4))
    shown = 0
    for i in diffs:
        if shown >= 20:
            break
        lo = max(0, i - 8)
        hi = min(n, i + 12)
        print("  %#08x  expected %s  got %s" % (i, a[lo:hi].hex(" "), b[lo:hi].hex(" ")))
        if show_words:
            w = i & ~3
            print("            word @%#08x expected %08x got %08x" %
                  (w, struct.unpack_from("<I", a, w)[0] if w + 4 <= n else 0,
                   struct.unpack_from("<I", b, w)[0] if w + 4 <= n else 0))
        shown += 1
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
