#!/usr/bin/env python3
"""Verify a file of `//@ XXXXXX`-marked functions, one at a time.

    python tools/batch.py src/accessors.c
    python tools/batch.py src/accessors.c --flags "-O2 -Xsched=1"
    python tools/batch.py src/gccold.c --compiler gcc-raw \
        --assembler /opt/psp-gcc/1.3.1/bin/psp-as

Each function is compiled on its own, so a file can hold hundreds of
independent functions without them changing each other's codegen.  The
header (everything before the first `//@` marker) is prepended to every
compile, which is where `extern` declarations belong.

The function text is the single line after the marker; multi-line bodies are
not supported, because the point is to batch trivial functions.  A marker may
carry flags of its own, separated by spaces after the address
(`//@ 11FA68 -O1`), which override the command-line `--flags` for that entry.
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import match


def entries(text, default_flags="-O2"):
    lines = text.splitlines()
    header = []
    i = 0
    while i < len(lines) and not lines[i].startswith("//@"):
        header.append(lines[i])
        i += 1
    prefix = "\n".join(header) + "\n"
    out = []
    while i < len(lines):
        line = lines[i]
        if line.startswith("//@"):
            fields = line[3:].split()
            addr = int(fields[0], 16)
            entry_flags = " ".join(fields[1:]) or default_flags
            body = lines[i + 1].strip() if i + 1 < len(lines) else ""
            out.append((addr, prefix + body + "\n", entry_flags))
            i += 2
        else:
            i += 1
    return out


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    path = pathlib.Path(argv[1])
    flags = (argv[argv.index("--flags") + 1]
             if "--flags" in argv else "-O2")
    if "--compiler" in argv:
        import os
        os.environ["PSP_CC"] = argv[argv.index("--compiler") + 1]
    if "--assembler" in argv:
        import os
        os.environ["PSP_AS"] = argv[argv.index("--assembler") + 1]
    items = entries(path.read_text(encoding="utf-8"), flags)
    passed = failed = 0
    for addr, source, entry_flags in items:
        size = match.function_size(addr)
        expected = match.target_bytes(addr, size)
        try:
            actual = match.build(addr, size, source, entry_flags)
        except SystemExit as exc:
            print("%08X  BUILD-FAIL  %s" % (addr, str(exc).splitlines()[0]))
            failed += 1
            continue
        if actual == expected:
            passed += 1
        else:
            bad = sum(1 for k in range(0, min(len(actual), len(expected)), 4)
                      if actual[k:k + 4] != expected[k:k + 4])
            print("%08X  FAIL  %d of %d instructions differ" %
                  (addr, bad, size // 4))
            failed += 1
    print("\n%d passed, %d failed of %d" % (passed, failed, len(items)))
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
