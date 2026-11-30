#!/usr/bin/env python3
"""Stage 4 go/no-go: match a corpus of tiny, unambiguous functions.

Each entry is (address, source).  The C is the most obvious reading of the
target instruction sequence, so a mismatch here means the compiler (or its
default flags) is wrong, not the C.

    python tools/corpus.py            # run everything, print a scoreboard
    python tools/corpus.py 0x128C     # one entry, with the diff
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import match

CORPUS = [
    # --- forced codegen: a single return value, nothing to schedule ---------
    (0x00128C, "int func_0000128C(void) { return 0x40; }\n"),
    (0x001255C, "int func_0001255C(void) { return 1; }\n"),
    (0x0013FA0, "int func_00013FA0(void) { return 0x44; }\n"),
    (0x0014160, "int func_00014160(void) { return 0xA5; }\n"),
    (0x0014D28, "int func_00014D28(void) { return 0x9A; }\n"),
    (0x0019EF8, "int func_00019EF8(int x) { return x + 0x30; }\n"),
    (0x0019F00, "int func_00019F00(int x) { return x + 0x40; }\n"),
    (0x001280, "void *func_00001280(void) { return (void *)0x2293CC; }\n"),
    (0x0001B2C, "extern char str_002699C4[];\n"
                "void *func_00001B2C(void) { return str_002699C4; }\n"),
    # --- empty bodies -------------------------------------------------------
    (0x00062AC, "void func_000062AC(void) { }\n"),
    (0x00105B8, "void func_000105B8(void) { }\n"),
    # --- one byte store: tests the andi + delay slot ------------------------
    (0x001AA04, "void func_0001AA04(char *p, unsigned char v) { p[0xC] = v; }\n"),
    (0x0001B348, "void func_0001B348(char *p, unsigned char v) { p[0x88] = v; }\n"),
    # --- table access: the case that already failed -------------------------
    (0x0001AE4, "extern void *ptr_0025CCE8[];\n"
                "void *func_00001AE4(int i) { return ptr_0025CCE8[i]; }\n"),
    # --- two zero stores + return self --------------------------------------
    (0x0015568, "struct P { int a; int b; };\n"
                "struct P *func_00015568(struct P *p) { p->a = 0; p->b = 0; return p; }\n"),
    # --- 14 instructions: a call, FPU conversion, callee-saved register -----
    (0x0003394, "extern float func_003370(void);\n"
                "int func_00003394(int unused, int n)\n"
                "{ return (int)((float)n * func_003370()); }\n"),
    (0x00033F4, "extern float func_003370(void);\n"
                "int func_000033F4(int unused, int n)\n"
                "{ return (int)((float)n / func_003370()); }\n"),
    # --- 22 instructions: a rotated loop, a call, three callee-saved regs ---
    # This one only matches with the scheduler at level 1 (see README Stage 5).
    (0x0004D5C, "extern void func_0F2C90(int, int);\n"
                "void func_00004D5C(int *p)\n"
                "{\n    int i;\n\n    p[2] = 0;\n    p[3] = 0;\n    p[4] = 0;\n"
                "    for (i = 0; i < 1; i++) {\n"
                "        func_0F2C90(p[5], 3);\n        p[5] = 0;\n        p++;\n"
                "    }\n}\n", ["-O2 -Xsched=1"]),
    # --- its neighbours: these do not care about the scheduler --------------
    (0x0004DB4, "void func_00004DB4(int *p, int v) { p[2] = v; }\n"),
    (0x0004DBC, "void func_00004DBC(int *p, int v) { p[3] = v; }\n"),
    (0x0004DC4, "void func_00004DC4(int *p, int v) { p[4] = v; }\n"),
    # --- table getters: the 0x1Axx-0x1Fxx region, default scheduler --------
    (0x001AFC, "extern void *ptr_0025C928[];\n"
               "void *func_00001AFC(int i) { return ptr_0025C928[i]; }\n"),
    (0x001B14, "extern void *ptr_0025D008[];\n"
               "void *func_00001B14(int i) { return ptr_0025D008[i]; }\n"),
    (0x001EB8, "extern void *ptr_002D8BA4[];\n"
               "void *func_00001EB8(int i) { return ptr_002D8BA4[i]; }\n"),
    (0x001ED0, "extern void *ptr_002D8BF0[];\n"
               "void *func_00001ED0(int i) { return ptr_002D8BF0[i]; }\n"),
    (0x001EE8, "extern void *ptr_002D8C3C[];\n"
               "void *func_00001EE8(int i) { return ptr_002D8C3C[i]; }\n"),
    (0x001F00, "extern void *ptr_002D8C88[];\n"
               "void *func_00001F00(int i) { return ptr_002D8C88[i]; }\n"),
    (0x001F18, "extern void *ptr_002D8DFC[];\n"
               "void *func_00001F18(int i) { return ptr_002D8DFC[i]; }\n"),
    # --- constant string getters --------------------------------------------
    (0x001B38, "void *func_00001B38(void) { return (void *)0x2699EC; }\n"),
    (0x001B44, "void *func_00001B44(void) { return (void *)0x269A14; }\n"),
    (0x001B50, "void *func_00001B50(void) { return (void *)0x269A38; }\n"),
    (0x001B5C, "void *func_00001B5C(void) { return (void *)0x269A68; }\n"),
    (0x001B68, "void *func_00001B68(void) { return (void *)0x269A90; }\n"),
    # --- float table lookup, 8-byte stride, scaled by 1/8 -------------------
    (0x0003370, "extern float str_00269FD0[];\n"
                "float func_00003370(int i) { return str_00269FD0[i * 2] * 0.125f; }\n"),
    # --- the same `lui; jr; addiu` shape in the later region -----------------
    (0x00E3330, "void *func_000E3330(void) { return (void *)0x2E4E80; }\n"),
    (0x00E6BEC, "void *func_000E6BEC(void) { return (void *)0x01EBA8; }\n"),
    (0x00E99BC, "void *func_000E99BC(void) { return (void *)0x2A73F0; }\n"),
    (0x00EEC78, "void *func_000EEC78(void) { return (void *)0x011800; }\n"),
    (0x0102C34, "void *func_00102C34(void) { return (void *)0x2C88B0; }\n"),
    (0x0144580, "void *func_00144580(void) { return (void *)0x010264; }\n"),
    (0x014EDB0, "void *func_0014EDB0(void) { return (void *)0x2EA50C; }\n"),
]

FLAGS = ["-O2", "-O2 -Xsched=1", "-O3", "-O1"]


def main(argv):
    only = int(argv[1], 16) if len(argv) > 1 else None
    passed = failed = 0
    for entry in CORPUS:
        addr, source = entry[0], entry[1]
        flagsets = entry[2] if len(entry) > 2 else FLAGS
        if only is not None and addr != only:
            continue
        size = match.function_size(addr)
        expected = match.target_bytes(addr, size)
        hit = None
        best = None
        for flags in flagsets:
            try:
                actual = match.build(addr, size, source, flags)
            except SystemExit:
                continue
            if actual == expected:
                hit = flags
                break
            n = sum(1 for i in range(0, min(len(actual), len(expected)), 4)
                    if actual[i:i + 4] != expected[i:i + 4])
            if best is None or n < best[1]:
                best = (flags, n)
        if hit:
            passed += 1
            print("%08X  PASS  %s" % (addr, hit))
        else:
            failed += 1
            print("%08X  FAIL  best %s, %d/%d differ"
                  % (addr, best[0] if best else "-", best[1] if best else size // 4,
                     size // 4))
            if only is not None:
                match.report(addr, size, expected,
                             match.build(addr, size, source, best[0]))
    if only is None:
        print("\n%d passed, %d failed of %d"
              % (passed, failed, passed + failed))
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
