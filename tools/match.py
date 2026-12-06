#!/usr/bin/env python3
"""Compile one C function and compare it against the original bytes.

This is the Stage 4 loop: write C for a function, run this, read the first
difference, adjust, repeat.

    python tools/match.py 0x00001AE4 src/probe_01AE4.c
    python tools/match.py 0x00001AE4 src/probe_01AE4.c --flags "-O2 -fno-if-conversion"
    python tools/match.py 0x00001AE4 src/probe_01AE4.c --all

The C file refers to globals by the names in config/symbols.txt
(`data_0025CCE8`, `func_00001AE4`, ...).  Those names are handed to the
assembler as absolute values, so `lui`/`addiu` pairs resolve to the same
immediates as in the linked binary and the comparison is pure bytes.

The compiler is SN Systems' pspsnc (the retail PSP compiler), run under Wine.
`--compiler gcc` switches to psp-gcc 3.3.3 from decomp.me's `psp-gcc-1.3.1`
tarball, which was ruled out in Stage 4: it cannot emit `ins`/`ext` and
allocates registers differently.
"""
from __future__ import annotations

import os
import pathlib
import struct
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import prx

ROOT = pathlib.Path(__file__).resolve().parent.parent
WORK = ROOT / "build" / "_match"

DEFAULT_FLAGS = ["-O2", "-O2 -Xsched=1", "-O3", "-O3 -Xsched=1", "-O1"]
SNC = "/opt/pspsnc/pspsnc.exe"
WINEPREFIX = "/root/.wine-psp"


def wsl_path(path):
    path = pathlib.Path(path).resolve()
    drive = path.drive.rstrip(":").lower()
    rest = str(path)[len(path.drive):].replace("\\", "/")
    return "/mnt/%s%s" % (drive, rest)


def function_size(addr):
    for line in (ROOT / "config" / "functions.txt").read_text(encoding="utf-8").splitlines():
        if line.startswith("#") or not line.strip():
            continue
        start, size = line.split()
        if int(start, 16) == addr:
            return int(size, 16)
    raise SystemExit("%08X is not a function start in config/functions.txt" % addr)


def build(addr, size, source, flags):
    """Compile, assemble against the symbol table, return the .text bytes."""
    WORK.mkdir(parents=True, exist_ok=True)
    src = WORK / "probe.c"
    src.write_text(source, encoding="utf-8", newline="\n")

    compiler = os.environ.get("PSP_CC", "snc")
    distro = os.environ.get("PSP_WSL_DISTRO", "Ubuntu-24.04")
    user = os.environ.get("PSP_WSL_USER", "root")
    symbols = wsl_path(ROOT / "config" / "symbols.txt")
    normli = wsl_path(ROOT / "tools" / "normli.py")
    out = wsl_path(WORK / "out.bin")
    workdir = "/dev/shm/match"

    if compiler in ("gcc", "gcc-raw"):
        cc = "'%s' %s -G0 -S -o probe.s probe.c" % (
            os.environ.get("PSP_GCC", "/opt/psp-gcc/1.3.1/bin/psp-gcc"), flags)
    else:
        cc = ("WINEDEBUG=-all WINEPREFIX=%s wine '%s' -c %s -G0 -S "
              "-o probe.s probe.c" % (WINEPREFIX, SNC, flags))

    # Both compilers are 32-bit 2000s binaries: they fail with EOVERFLOW on a
    # filesystem with 64-bit inodes, so they run on tmpfs.  Everything is
    # logged to a file because a lingering wineserver keeps the pipe open.
    # `gcc-raw` keeps the assembler's `li` choice: psp-gcc 3.3.3 then emits
    # `addiu` for small constants, which is what a few retail functions use.
    #
    # The probe is assembled at the target address so that a jump to a local
    # label inside the function (gcc block reordering, tail blocks) encodes
    # the real absolute target instead of its section offset.
    steps = [
        "set -e",
        "mkdir -p %s && cd %s" % (workdir, workdir),
        "exec 3>&1 1>log 2>&1",
        "cp '%s' probe.c" % wsl_path(src),
        "printf '.text\\n.org %d\\n' > base.s" % addr,
        cc,
    ]
    if compiler != "gcc-raw":
        steps.append("python3 '%s' probe.s probe.li.s" % normli)
        steps.append("cat '%s' base.s probe.li.s > full.s" % symbols)
    else:
        steps.append("cat '%s' base.s probe.s > full.s" % symbols)
    steps += [
        "'%s' -EL -o probe.o full.s" % os.environ.get(
            "PSP_AS", "/root/pspdev/bin/psp-as"),
        "'%s' -O binary -j .text probe.o out.bin" % os.environ.get(
            "PSP_OBJCOPY", "/root/pspdev/bin/psp-objcopy"),
        "cp out.bin '%s'" % out,
        "exec 1>&3 2>&3",
        "cat log",
    ]
    script = "\n".join(steps)
    run = subprocess.run(
        ["wsl", "-d", distro, "-u", user, "--", "bash", "-lc", script],
        capture_output=True, text=True, encoding="utf-8", errors="replace")
    if run.returncode != 0:
        raise SystemExit("build failed:\n" + run.stdout + run.stderr)
    blob = (WORK / "out.bin").read_bytes()
    return blob[addr:addr + size]


def target_bytes(addr, size):
    elf = prx.read(ROOT / "pkon.elf")
    text = elf["shdrs"][1]
    return elf["_data"][text["offset"] + addr:text["offset"] + addr + size]


def report(addr, size, expected, actual):
    if actual == expected:
        return 0
    if len(actual) != size:
        print("    size %d, expected %d" % (len(actual), size))
    n = min(len(actual), len(expected))
    diffs = [i for i in range(0, n, 4)
             if actual[i:i + 4] != expected[i:i + 4]]
    print("    %d of %d instructions differ" % (len(diffs), size // 4))
    for i in diffs[:6]:
        print("      %08X  expected %08x  got %08x" %
              (addr + i,
               struct.unpack_from("<I", expected, i)[0],
               struct.unpack_from("<I", actual, i)[0]))
    return 1


def disassemble(addr, blob):
    import rabbitizer
    rabbitizer.config.pseudos_enablePseudos = False
    for i in range(0, len(blob) - 3, 4):
        word = struct.unpack_from("<I", blob, i)[0]
        print("      %08X  %s" % (addr + i,
                                  rabbitizer.Instruction(word, addr + i).disassemble().rstrip()))


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    addr = int(argv[1], 16)
    source = pathlib.Path(argv[2]).read_text(encoding="utf-8")
    size = function_size(addr)

    if "--flags" in argv:
        flagsets = [argv[argv.index("--flags") + 1]]
    elif "--all" in argv:
        flagsets = DEFAULT_FLAGS
    else:
        flagsets = ["-O2"]

    expected = target_bytes(addr, size)
    print("%08X  %d bytes  (%d instructions)" % (addr, size, size // 4))

    best = None
    for flags in flagsets:
        print("  %s" % flags)
        try:
            actual = build(addr, size, source, flags)
        except SystemExit as exc:
            print("    " + str(exc).replace("\n", "\n    "))
            continue
        bad = report(addr, size, expected, actual)
        if bad == 0:
            print("    MATCH")
            return 0
        if "--show" in argv:
            print("    expected:")
            disassemble(addr, expected)
            print("    got:")
            disassemble(addr, actual)
        if best is None or bad < best[1]:
            best = (flags, bad)

    if best:
        print("\nbest: %s" % best[0])
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
