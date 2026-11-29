# Houkago Live Matching Decompilation Project

A matching (byte-identical) decompilation of **K-ON! Houkago Live!!** for the
PSP — disc `ULJM-05709`, module `pkon`.

The goal is to reconstruct the original C/C++ source so that recompiling it
with the original toolchain produces the exact same executable.

> **Legal.** No copyrighted content lives in this repository. The executable,
> the ISO and the extracted assets are gitignored and must come from your own
> copy of the game. Only hand-written source, tooling and documentation are
> committed.

---

## Status

| Gate | What it proves | State |
|---|---|---|
| **G1 container** | The ELF is fully described by its own section table: rebuilding it from `config/sections.json` reproduces the file byte for byte. | **PASS** |
| **G2 `.text`** | All 515,222 instructions disassemble to GNU as source that reassembles to the original 2,060,888 bytes. | **PASS** |
| **G3 symbols** | `.text` is partitioned into 6,391 functions, every `jal` target is a function start, and all 52,101 symbols are unique and assemble. | **PASS** |
| **G4 toolchain** | 17 of 17 probe functions compile to the original bytes with SN Systems `pspsnc 1.2.7503.0 -O2 -G0`. | **PASS** |

```
$ python tools/verify.py
G1 container  PASS  eda890135ea4aee1a8d0a82b2f00a7159060c58498a6705df7518b36e46b85b1
identical: 2060888 bytes, sha256 1c66037dbd5539b6a7e77c83c57ce889073dedab04575891f9c0f43edaacd689
G2 .text      PASS  2060888 bytes  1c66037dbd5539b6a7e77c83c57ce889073dedab04575891f9c0f43edaacd689
```

```
$ python tools/symbols.py
functions      6391  (4609 with a stack frame, 1782 leaf)
  covered      2060888 of 2060888 bytes (100.0%)
  size         min 8  median 128  max 19048 bytes
strings        14277
call targets   5418 distinct
text refs      4414 distinct targets
data pointers  24379
symbols        text 9017, rodata 30954, data 12130, bss 0, outside 0
```

The foundation is therefore provably correct: the container model is complete
and the disassembly is lossless, and the compiler that built the game is known
and reproduces small functions byte for byte. Scaling up the C reconstruction
is the next phase.

---

## The target

`pkon.elf` is the decrypted `EBOOT.BIN` (the EBOOT is this file plus a 344-byte
trailer). It is **not** committed.

| | |
|---|---|
| SHA-256 | `eda890135ea4aee1a8d0a82b2f00a7159060c58498a6705df7518b36e46b85b1` |
| Size | 4,019,288 bytes |
| Format | ELF32 little-endian, `ET_SCE_PRX` (`0xFFA0`), MIPS Allegrex, entry `0x000FC1F8` |
| Module | `pkon`, `gp_value = 0`, 1 export |
| Imports | 25 SDK libraries, 238 functions |
| Sections | 55, **all names stripped** (`.shstrtab` is a single NUL) |
| Relocations | 108,256 (`SHT_PSP_REL`): 93,185 on `.text`, 12,686 on `.rodata`, 11,693 on `.data` |

| Section | Address | Size |
|---|---|---|
| `.text` | `0x00000000` | `0x1F7258` (2,060,888) |
| `.rodata` | `0x001F81B0` | `0x0DC520` (902,432) |
| `.data` | `0x002D46D0` | `0x17410` + `0x15F0` |
| `.bss` | `0x002ED280` | `0xB6CDC` (748,764) |

Because the PRX is linked at vaddr 0, a symbol's section offset **is** its
address — which is what makes direct byte comparison and label-based assembly
work without any linker script.

### Compiler

The CRT prologue at `0x0FC1F8` reports two version numbers:

```asm
lui   $v0, 0x602
jal   sceKernelSetCompiledSdkVersion   ; 0x06020010  -> SDK 6.02.0010
ori   $a0, $v0, 0x10

lui   $v0, 0x3
jal   sceKernelSetCompilerVersion      ; 0x00030306  -> GCC 3.3.6
ori   $a0, $v0, 0x306
```

The `3.3.6` is a **GCC-compatibility number**, not the compiler that built the
game. Stage 4 established the real one by measurement:

> **The game was built with SN Systems' `pspsnc` 1.2.7503.0** (SNC C/C++ for
> PSP, from proDG), not with psp-gcc.

Three independent signals, each reproduced by `pspsnc` and by no build of
psp-gcc:

| Signal | Target | psp-gcc 3.3.3 | pspsnc 1.2.7503 |
|---|---|---|---|
| `ins` / `ext` | 100 / 45 | never emitted (`srl`+`andi`) | yes |
| `li` of a small positive | `ori $r,$0,K` ×38,014 (vs 3,796 `addiu`, all negative) | always `addiu` | `ori` |
| `return ptr[i]` | base in `$a1`, `sll` between `lui`/`addiu` | base in `$v0` | exact match |
| `p->a=0; p->b=0; return p` | `sw; sw; jr; move` | `move; sw; jr; sw` | exact match |

The `ori` case is not the assembler: Sony's own binutils 2.14+allegrex (`as` in
the psp-gcc tarball) also expands `li` to `addiu`. SNC emits `ori` itself.

Other target facts:

* **`-G0`**: not a single `gp`-relative load or store in 2 MB.
* Hardware single-precision FPU (10,724 `cop1` instructions), no general VFPU
  codegen — but `.text` contains **147 hand-written VFPU instructions**
  (unaligned copy loops built from `lwr`/`lwl` + `mtv` + `sv.q`).
* **No exceptions**: no `.eh_frame`, no `gcc_except_table`, no `_Z` symbols.
* Allegrex codegen in use: `seb` 83, `seh` 31, `min` 119, `max` 57, `ins` 100,
  `ext` 45, `movz` 55, `movn` 91, `madd` 2.
* `jal` delay slots are filled ~92% of the time.

### Stage 4 result: 17/17

`tools/corpus.py` compiles a set of unambiguous functions and compares the
result byte for byte. With `pspsnc -O2` every one matches:

```
$ python tools/corpus.py
0000128C  PASS  -O2    00001280  PASS  -O2    00001AA04  PASS  -O2
0001255C  PASS  -O2    00001B2C  PASS  -O2    00001B348  PASS  -O2
00013FA0  PASS  -O2    000062AC  PASS  -O2    00001AE4   PASS  -O2
00014160  PASS  -O2    000105B8  PASS  -O2    00015568   PASS  -O2
00014D28  PASS  -O2    00019EF8  PASS  -O2    00003394   PASS  -O2
                       00019F00  PASS  -O2    000033F4   PASS  -O2
17 passed, 0 failed of 17
```

Ten are 2–6 instruction leaves; the last two are 14 instructions each with a
call, a float conversion and a callee-saved register, which is what makes this
a scaling result rather than a toy one:

```c
extern float func_003370(void);
int func_00003394(int unused, int n) { return (int)((float)n * func_003370()); }
```

The same corpus scores 10/17 with psp-gcc 3.3.3, and the seven it misses
include every function with a call, a table index or two stores. Byte-identical
matching is therefore possible, and the toolchain question is settled.

---

## Layout

```
tools/prx.py       ELF/PRX container model: parse, dump, rebuild, relocations
tools/split.py     .text -> asm/text.s (linear, pseudo-instructions disabled)
tools/check.py     byte comparison with a first-difference report
tools/symbols.py   symbol map and function boundaries
tools/verify.py    runs G1 and G2 end to end
tools/match.py     compile one C function and compare it with the target
tools/corpus.py    the 15-function Stage 4 regression set
tools/normli.py    rewrite psp-gcc's `li` to the encoding the target uses
config/sections.json   frozen description of the 55 sections + module/stub data
config/functions.txt   6,391 function boundaries (start, size)
config/symbols.txt     52,101 symbols, derived from relocations and strings
asm/               generated by split.py (gitignored)
build/             generated output (gitignored)
src/               reconstructed C/C++ (empty until matching starts)
```

`asm/` is deliberately not committed: it is derived from the copyrighted
binary. `python tools/split.py` regenerates it in about a second.

## Requirements

* Python 3.9+ with `spimdisasm` (which brings `rabbitizer`):
  `python -m pip install spimdisasm`
* `psp-as` and `psp-objcopy` from [pspdev](https://pspdev.github.io/installation.html).
  Only binutils is used — its codegen is irrelevant here, since G2 is pure
  reassembly.
* The matching compiler: `pspsnc` 1.2.7503.0 from
  [decompme/compilers](https://github.com/decompme/compilers/releases/download/compilers/pspsnc_1.2.7503.0.tar.gz),
  unpacked to `/opt/pspsnc`, run under Wine (`wine`, `wine32:i386`, `wine64`
  from apt). It is a 32-bit Windows binary.
* On Windows the assembler is invoked through WSL (`Ubuntu-24.04`, root).
  Override with `PSP_WSL_DISTRO`, `PSP_WSL_USER`, `PSP_AS`, `PSP_OBJCOPY`,
  and `PSP_CC` (`snc` default, `gcc` for the ruled-out psp-gcc path).

## Usage

```bash
cp /path/to/decrypted/EBOOT.BIN pkon.elf   # 4,019,632-byte ELF, not committed
python tools/prx.py info pkon.elf          # section/import report
python tools/verify.py --split             # G1 + G2
python tools/corpus.py                     # Stage 4 regression: expect 17/17
python tools/match.py 0x00015568 src/probe_015568.c --all --show
```

`verify.py` regenerates `asm/text.s` when it is missing; `--split` forces it.
`match.py` prints the first differing words and, with `--show`, both
disassemblies.

---

## Roadmap

| Stage | Content | State |
|---|---|---|
| 0 | Target lock, container model | done |
| 1 | G1 — byte-identical container rebuild | done |
| 2 | G2 — byte-identical `.text` round-trip | done |
| 3 | Symbol map: collapse 108k relocations into named strings, vtables and jump tables; separate game code from statically linked Sony libc/libstdc++ | done |
| 4 | Compiler identification and first matched functions: **SN Systems `pspsnc` 1.2.7503.0**, `-O2 -G0`; 17/17 probe functions byte-identical | done |
| 5 | Scale up, subsystem by subsystem | next |

Stage 4 is the go/no-go and it passed: the compiler is known and reproducible,
so a function can be matched by writing C and running one command. Everything
before it is deterministic and already proven.

---

## Symbol map

`tools/symbols.py` combines the three sources of truth in the binary:

* the **relocation tables** — 93,185 on `.text`, which name every address the
  code refers to; 24,379 `R_MIPS_32` pointers in `.rodata`/`.data`;
* the **printable runs** in `.rodata` — 14,277 of them, including the class and
  assert strings (`bool clPKONStage::clPimpl::Init(clStageInitParam *)`);
* the **jump targets** in `.text` — 5,418 `jal` targets, which are function
  entries by definition.

Function boundaries come from walking each seed to the next return, tail call or
closed loop, repairing the gaps, then forcing every `jal` target to be a
function start. Two cases need care:

* `b` (`beq $zero, $zero`) is a compiler `goto`, not a function end — unless it
  closes a loop right before the next function's prologue.
* `jr $at` is a `switch` dispatch: the case bodies follow it inside the same
  function, so it is not an end either. `0x000A4890` is one 19 KB function with
  13 switches and a single epilogue.

The result is 6,391 functions covering all 2,060,888 bytes with no overlap —
within 0.4% of Ghidra's independent 6,366. 4,609 have a stack frame, 1,782 are
leaf; the median is 128 bytes.

`config/symbols.txt` names strings by address only (`str_001F822A`): the file is
committed, and the strings belong to the game. The readable version is
`build/symbols_named.txt`, generated locally and gitignored.
