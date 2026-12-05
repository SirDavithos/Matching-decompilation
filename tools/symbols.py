#!/usr/bin/env python3
"""Build the symbol map and function boundaries for pkon.elf.

Three sources of truth are combined:

  * the relocation tables, which name every address the code and data refer to
    (R_MIPS_HI16/LO16 pairs in .text, R_MIPS_32 pointers in .rodata/.data);
  * the printable runs in .rodata, which are the game's own file paths, assert
    strings and class names -- the best naming resource in the binary;
  * the jump targets in .text, which seed function boundaries.

Outputs:
  config/symbols.txt     committed; sanitised names, no game text
  config/functions.txt   committed; function boundaries
  build/strings.txt      gitignored; full string text for local navigation

    python tools/symbols.py [pkon.elf]
"""
from __future__ import annotations

import pathlib
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))

import rabbitizer
from rabbitizer import InstrCategory, Instruction

import prx

ROOT = pathlib.Path(__file__).resolve().parent.parent
CATEGORY = InstrCategory.R4000ALLEGREX
SP = rabbitizer.RegGprO32.sp
AT = rabbitizer.RegGprO32.at

R_MIPS_32 = 2
R_MIPS_26 = 4
R_MIPS_HI16 = 5
R_MIPS_LO16 = 6

NAME_OK = re.compile(r"[^A-Za-z0-9_]+")


def sanitize(text, limit=48):
    name = NAME_OK.sub("_", text).strip("_")
    if len(name) > limit:
        name = name[:limit].rstrip("_")
    if not name or name[0].isdigit():
        name = "s_" + name
    return name


def signed16(value):
    return value - 0x10000 if value & 0x8000 else value


class Target:
    """What a referenced address points at."""

    def __init__(self, elf):
        self.elf = elf
        self.sections = [s for s in elf["shdrs"] if s["type"] != prx.SHT_NOBITS]
        self.bss = [s for s in elf["shdrs"] if s["type"] == prx.SHT_NOBITS]

    def find(self, addr):
        for s in self.sections:
            if s["addr"] <= addr < s["addr"] + s["size"]:
                return s
        for s in self.bss:
            if s["addr"] <= addr < s["addr"] + s["size"]:
                return s
        return None


def scan_text(elf):
    """Decode .text and pair every HI16/LO16 relocation into a target address."""
    text = elf["shdrs"][1]
    data = elf["_data"]
    rel = {o: t for o, t, _ in prx.relocs(elf, 2)}

    calls = []         # jal targets: definite function entries
    jumps = []         # j targets: tail calls *and* intra-function gotos
    refs = []          # (instruction vram, target address)
    pending = {}       # register -> hi value, from a relocated lui
    words = []

    for i in range(text["size"] // 4):
        vram = i * 4
        word = struct.unpack_from("<I", data, text["offset"] + vram)[0]
        ins = Instruction(word, vram, category=CATEGORY)
        words.append(ins)

        kind = rel.get(vram)
        if kind == R_MIPS_HI16:
            pending[ins.rt] = (ins.getImmediate() & 0xFFFF) << 16
        elif kind == R_MIPS_LO16:
            base = ins.rs
            if base in pending:
                refs.append((vram, pending[base] + signed16(ins.getImmediate())))
        elif kind == R_MIPS_26:
            (calls if ins.getOpcodeName() == "jal" else jumps).append(
                ins.getBranchVramGeneric())

        if ins.isBranch() or ins.isJump():
            pending.clear()
    return words, calls, jumps, refs


def scan_pointers(elf):
    """Every R_MIPS_32 in .rodata/.data is a pointer; the word value is the target."""
    data = elf["_data"]
    out = []
    for index in (42, 44):
        for offset, rtype, _ in prx.relocs(elf, index):
            if rtype != R_MIPS_32:
                continue
            out.append((offset, struct.unpack_from("<I", data, offset + prx._vaddr_delta(elf))[0]))
    return out


def scan_strings(elf):
    """Printable ASCII runs in .rodata, which is where the naming gold lives."""
    rodata = elf["shdrs"][41]
    blob = elf["_data"][rodata["offset"]:rodata["offset"] + rodata["size"]]
    out = []
    start = None
    for i, byte in enumerate(blob):
        printable = 0x20 <= byte < 0x7F
        if printable and start is None:
            start = i
        elif not printable and start is not None:
            if i - start >= 4:
                out.append((rodata["addr"] + start, blob[start:i].decode("latin1")))
            start = None
    return out


def is_prologue(ins):
    return ins.getOpcodeName() == "addiu" and ins.rt == SP and ins.rs == SP and \
        signed16(ins.getImmediate()) < 0


def terminates_function(words, i):
    """True where a function body stops at instruction i.

    `jr $at` is how GCC dispatches a switch: the case bodies follow it in
    address order, inside the same function, so it is not an end.  `jr` to any
    other register is a tail call, and so is a plain `j`; `jal`/`jalr` are
    calls.  `b` (`beq $zero, $zero`) is a compiler goto -- except when it closes
    a loop at the end of a function, which is when the instruction after its
    delay slot opens a new one with a stack frame.
    """
    ins = words[i]
    if ins.isJrRa():
        return True
    if ins.isJump() and not ins.isFunctionCall():
        return not (ins.getOpcodeName() == "jr" and ins.rs == AT)
    if ins.isUnconditionalBranch():
        return i + 2 < len(words) and is_prologue(words[i + 2])
    return False


def looks_like_entry(words, i):
    if i == 0:
        return True
    if is_prologue(words[i]):
        return True
    for back in (1, 2):
        if i - back >= 0 and terminates_function(words, i - back):
            return True
    return False


def find_functions(words, seeds, entries):
    """Split .text into functions: seeded walks, then gap repair.

    A walk runs until a return, a tail call, or a closed loop.  Gaps left
    between two seeds are the multi-return tails of the previous function,
    unless they open with a stack frame, in which case they are a function that
    nothing calls directly.  Finally, every `jal` target is forced to be a
    function start: a call target is by definition an entry point, so if one
    lands inside a body the body is split there.

    Returns [(start, end)] in byte addresses.
    """
    n = len(words)
    owner = [-1] * n
    funcs = []          # [start_index, end_index]

    def walk(start):
        fid = len(funcs)
        i = start
        while i < n:
            if owner[i] != -1:
                break
            owner[i] = fid
            if terminates_function(words, i):
                if i + 1 < n and owner[i + 1] == -1:
                    owner[i + 1] = fid
                i += 2
                break
            i += 1
        funcs.append([start, min(i, n)])

    for seed in sorted({s // 4 for s in seeds}):
        if owner[seed] == -1:
            walk(seed)

    # Gap repair.
    i = 0
    while i < n:
        if owner[i] != -1:
            i += 1
            continue
        start = i
        while i < n and owner[i] == -1:
            i += 1
        end = i
        previous = next((fid for fid, f in enumerate(funcs) if f[1] == start), None)
        if previous is not None and not is_prologue(words[start]):
            funcs[previous][1] = end
            for k in range(start, end):
                owner[k] = previous
        else:
            fid = len(funcs)
            funcs.append([start, end])
            for k in range(start, end):
                owner[k] = fid

    # Force every call target to be a function start.
    cuts = sorted({a // 4 for a in entries} - {f[0] for f in funcs})
    for cut in cuts:
        fid = owner[cut]
        if fid < 0:
            continue
        for f in funcs:
            if f[0] < cut < f[1]:
                break
        else:
            continue
        f = funcs[fid]
        tail = [cut, f[1]]
        f[1] = cut
        new = len(funcs)
        funcs.append(tail)
        for k in range(cut, tail[1]):
            owner[k] = new

    return sorted((s * 4, e * 4) for s, e in funcs), owner


def main(argv):
    elf_path = argv[1] if len(argv) > 1 else str(ROOT / "pkon.elf")
    rabbitizer.config.pseudos_enablePseudos = False

    elf = prx.read(elf_path)
    text = elf["shdrs"][1]
    locate = Target(elf)

    words, calls, jumps, refs = scan_text(elf)
    pointers = scan_pointers(elf)
    strings = scan_strings(elf)
    string_at = dict(strings)

    # A `jal` target is always a function entry.  A `j` target may also be an
    # intra-function goto, and an R_MIPS_32 pointer into .text is usually a
    # jump-table case label or a vtable slot, so both are only trusted when the
    # address actually opens a function.
    seeds = {0xFC1F8}                       # module entry point
    seeds |= {a for a in calls if 0 <= a < text["size"] and a % 4 == 0}
    for addr in jumps + [a for _, a in pointers]:
        if 0 <= addr < text["size"] and addr % 4 == 0 and looks_like_entry(words, addr // 4):
            seeds.add(addr)

    funcs, owner = find_functions(
        words, seeds, {a for a in calls if 0 <= a < text["size"]})

    # Self-check: the split must be a partition of .text, and every call target
    # must be a function start.
    assert funcs[0][0] == 0 and funcs[-1][1] == text["size"]
    assert all(funcs[k][0] == funcs[k - 1][1] for k in range(1, len(funcs)))
    assert all(e > s and s % 4 == 0 for s, e in funcs)
    assert {a for a in calls if 0 <= a < text["size"]} <= {s for s, _ in funcs}

    # --- names -------------------------------------------------------------
    # config/symbols.txt is committed, so it must not carry text taken from the
    # target: strings are named by address there, and get their readable name
    # in build/symbols_named.txt, which stays local.
    symbols = {}
    pretty = {}
    func_starts = {start for start, _ in funcs}
    for start in func_starts:
        symbols[start] = "func_%06X" % start

    def name_string(addr, text_):
        symbols.setdefault(addr, "str_%08X" % addr)
        pretty.setdefault(addr, "str_%s_%08X" % (sanitize(text_, 40), addr))

    for addr, text_ in strings:
        name_string(addr, text_)
    for source, addr in pointers:
        symbols.setdefault(source, "ptr_%08X" % source)
        if addr in string_at:
            name_string(addr, string_at[addr])
        elif addr in func_starts:
            symbols.setdefault(addr, "func_%06X" % addr)
        elif locate.find(addr) is elf["shdrs"][1]:
            symbols.setdefault(addr, "jtbl_%08X" % addr)
        else:
            symbols.setdefault(addr, "data_%08X" % addr)
    for vram, addr in refs:
        if addr not in symbols:
            # A lui/addiu pair that materialises a .text address is a computed
            # goto: the address is a jump table or a case-label block.
            if locate.find(addr) is elf["shdrs"][1]:
                symbols[addr] = "jtbl_%08X" % addr
            else:
                symbols[addr] = "data_%08X" % addr
    # Direct calls can leave the main .text (init/fini fragments are separate
    # sections).  They still need a name so `jal` assembles to their address.
    for addr in calls + jumps:
        if addr not in symbols and not (0 <= addr < text["size"]):
            symbols[addr] = "func_%06X" % addr

    # --- report ------------------------------------------------------------
    kinds = {"text": 0, "rodata": 0, "data": 0, "bss": 0, "outside": 0}
    for addr in symbols:
        sh = locate.find(addr)
        if sh is None:
            kinds["outside"] += 1
        elif sh is elf["shdrs"][1]:
            kinds["text"] += 1
        elif sh is elf["shdrs"][41]:
            kinds["rodata"] += 1
        elif sh["type"] == prx.SHT_NOBITS:
            kinds["bss"] += 1
        else:
            kinds["data"] += 1

    covered = sum(e - s for s, e in funcs)
    framed = sum(1 for s, _ in funcs
                 if words[s // 4].getOpcodeName() == "addiu"
                 and words[s // 4].rt == SP and words[s // 4].rs == SP)
    sizes = sorted(e - s for s, e in funcs)

    print("functions      %d  (%d with a stack frame, %d leaf)" %
          (len(funcs), framed, len(funcs) - framed))
    print("  covered      %d of %d bytes (%.1f%%)" %
          (covered, text["size"], 100.0 * covered / text["size"]))
    print("  size         min %d  median %d  max %d bytes" %
          (sizes[0], sizes[len(sizes) // 2], sizes[-1]))
    print("strings        %d" % len(strings))
    print("call targets   %d distinct" % len({a for a in calls}))
    print("text refs      %d distinct targets" % len({a for _, a in refs}))
    print("data pointers  %d" % len(pointers))
    print("symbols        %s" % ", ".join("%s %d" % kv for kv in kinds.items()))

    # --- write -------------------------------------------------------------
    config = ROOT / "config"
    config.mkdir(exist_ok=True)
    lines = ["# pkon.elf symbols, generated by tools/symbols.py"]
    for addr in sorted(symbols):
        lines.append("%s = 0x%08X" % (symbols[addr], addr))
    (config / "symbols.txt").write_text("\n".join(lines) + "\n",
                                        encoding="utf-8", newline="\n")

    flines = ["# start size  (bytes)  -- heuristic, see tools/symbols.py"]
    flines += ["%08X %06X" % (s, e - s) for s, e in funcs]
    (config / "functions.txt").write_text("\n".join(flines) + "\n",
                                          encoding="utf-8", newline="\n")

    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    nlines = ["# pkon.elf symbols with readable string names -- local only"]
    for addr in sorted(symbols):
        nlines.append("%s = 0x%08X" % (pretty.get(addr, symbols[addr]), addr))
    (build / "symbols_named.txt").write_text("\n".join(nlines) + "\n",
                                             encoding="utf-8", newline="\n")

    slines = ["# address  string  -- local only, not committed"]
    slines += ["%08X  %s" % (addr, text_) for addr, text_ in strings]
    (build / "strings.txt").write_text("\n".join(slines) + "\n",
                                       encoding="utf-8", newline="\n")

    print("\nwrote config/symbols.txt (%d), config/functions.txt (%d), "
          "build/strings.txt, build/symbols_named.txt" % (len(symbols), len(funcs)))


if __name__ == "__main__":
    main(sys.argv)
