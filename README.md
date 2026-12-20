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
| **G4 toolchain** | 41 of 41 probe functions compile to the original bytes with SN Systems `pspsnc 1.2.7503.0`. | **PASS** |

**Progress:** 1415 of 6,391 functions matched (22.14%), covering 41,260 of
2,060,888 `.text` bytes (2.00%). The matched set is deliberately biased toward
very small functions; byte coverage is the honest number. `python
tools/progress.py` prints both.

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

### Mixed toolchain

The binary is **not** the output of one compiler. A minority of functions only
matches psp-gcc 3.3.3, and the tell is always the same: the code has an
`addiu`/`addu` where SNC would emit `ori`/`or`, or the address temporary sits in
`$v1` where SNC uses `$a0`/`$a1`. Both are psp-gcc's register allocator and
assembler `li` expansion, not hand-written assembly.

So `tools/match.py` takes `PSP_CC=snc` (default), `gcc`, or `gcc-raw`:

* `gcc` runs psp-gcc, then rewrites `li` to `ori` (what SNC would emit).
* `gcc-raw` runs psp-gcc and leaves `li` alone, so binutils picks `addiu`.
  This is the mode that reproduces the retail constant stubs, the `$v1`
  address temporaries, `long long` loads with the low word first, and
  `beq`+`nop` guarded stores (with `-fno-delayed-branch`).

`tools/batch.py --compiler gcc-raw` selects it for a whole file. That is how
`src/gcc1.c`, `src/gcc2.c` and `src/gcc3.c` are verified.

A second psp-gcc signal is the **assembler**, not the compiler: the 2004
`psp-as` shipped in the same tarball encodes a register move as
`addu rd,rs,$zero`, while current pspdev `psp-as` emits `or`. Pass
`--assembler /opt/psp-gcc/1.3.1/bin/psp-as` (or set `PSP_AS`) to reproduce it;
`src/gccold.c`, `src/gccold2.c` and `src/gccold3.c` need that pair. Absolute addresses in those
files are written with the `config/symbols.txt` name (`jtbl_000AFD64`,
`str_002CF438`, ...) so gcc emits the target's symbolic `lui`/`addiu` pair
instead of a folded `li`.

Other target facts:

* **`-G0`**: not a single `gp`-relative load or store in 2 MB.
* Hardware single-precision FPU (10,724 `cop1` instructions), no general VFPU
  codegen — but `.text` contains **147 hand-written VFPU instructions**
  (unaligned copy loops built from `lwr`/`lwl` + `mtv` + `sv.q`).
* **No exceptions**: no `.eh_frame`, no `gcc_except_table`, no `_Z` symbols.
* Allegrex codegen in use: `seb` 83, `seh` 31, `min` 119, `max` 57, `ins` 100,
  `ext` 45, `movz` 55, `movn` 91, `madd` 2.
* `jal` delay slots are filled ~92% of the time.

### Stage 4 result: 41/41

`tools/corpus.py` compiles a set of unambiguous functions and compares the
result byte for byte. Every one matches:

```
$ python tools/corpus.py
0000128C  PASS  -O2
0001255C  PASS  -O2
00013FA0  PASS  -O2
00014160  PASS  -O2
00014D28  PASS  -O2
00019EF8  PASS  -O2
00019F00  PASS  -O2
00001280  PASS  -O2
00001B2C  PASS  -O2
000062AC  PASS  -O2
000105B8  PASS  -O2
0001AA04  PASS  -O2
0001B348  PASS  -O2
00001AE4  PASS  -O2
00015568  PASS  -O2
00003394  PASS  -O2
000033F4  PASS  -O2
00004D5C  PASS  -O2 -Xsched=1
00004DB4  PASS  -O2
00004DBC  PASS  -O2
00004DC4  PASS  -O2
00001AFC  PASS  -O2
00001B14  PASS  -O2
00001EB8  PASS  -O2
00001ED0  PASS  -O2
00001EE8  PASS  -O2
00001F00  PASS  -O2
00001F18  PASS  -O2
00001B38  PASS  -O2
00001B44  PASS  -O2
00001B50  PASS  -O2
00001B5C  PASS  -O2
00001B68  PASS  -O2
00003370  PASS  -O2
000E3330  PASS  -O2
000E6BEC  PASS  -O2
000E99BC  PASS  -O2
000EEC78  PASS  -O2
00102C34  PASS  -O2
00144580  PASS  -O2
0014EDB0  PASS  -O2
41 passed, 0 failed of 41
```

Most are 2–6 instruction leaves. The 14-instruction pair has a call, a float
conversion and a callee-saved register:

```c
extern float func_003370(void);
int func_00003394(int unused, int n) { return (int)((float)n * func_003370()); }
```

The table and string getters (`src/probe_1AFC.c`) and the scaled float lookup
(`src/probe_3370.c`) are the first batch past the original 18: thirteen more
functions, all `return ptr[i]` / `return (void *)K` shapes, all at the default
`-O2`. That is 41/41.

### Stage 5 result: 0x4D5C

The first function well past the corpus is `func_00004D5C`, 22 instructions
with a rotated loop, a call and three callee-saved registers:

```c
extern void func_0F2C90(int, int);
void func_00004D5C(int *p)
{
    int i;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    for (i = 0; i < 1; i++) {
        func_0F2C90(p[5], 3);
        p[5] = 0;
        p++;
    }
}
```

With the default `-O2` the loop body matches but the scheduler hoists the three
zero stores into the register-save slots of the prologue. `-Xsched=1` keeps the
prologue in source order and reproduces the function exactly:

```
$ python tools/match.py 0x4D5C src/probe_04D5C.c --flags "-O2 -Xsched=1" --show
00004D5C  88 bytes  (22 instructions)
  -O2 -Xsched=1
    MATCH
```

`-Xsched` is an SNC control variable (`sched0`/`sched2` appear in its built-in
`-O` presets; level 1 is not a preset). It is therefore a build flag, not a
source construct. `func_00001AE4` in the corpus matches only at the default
`-Xsched=2`, so the retail build did not use one setting for the whole module.
`match.py` now tries `-O2` and `-O2 -Xsched=1` by default.

The three neighbours `func_00004DB4`, `func_00004DBC` and `func_00004DC4`
(one store each, source in `src/probe_04DB4.c`) match at the default `-O2`, so
the setting is not file-wide either: within the same few hundred bytes one
function needs level 1 and three do not. Whether the split is per-object (one
`.c` per function) or per-region is still open; what is settled is that the
flag has to be recorded **per function**, which is why the corpus accepts a
per-entry flag list.

One cluster resists C: the small wrappers at `0x4EDC`–`0x5008` all load
`p[2]`, test it, and either clear a struct or tail-call a helper, but every
source shape tried (early return, single-exit if/else, `goto`, ternary) leaves
5–13 instructions different, and none of `-Xsched`, `-O1`/`-O3` or the
`branchless`/`mopt`/`flow`/`reg`/`deadstore`/`xopt` control variables closes
the gap. They contain unreachable `beq $zero,$zero` blocks, which a C compiler
does not normally emit, so they are a candidate for hand-written `.s` matching
rather than more C.

Two near-misses are recorded so they are not re-derived: `func_000014C0`
(22 instructions) stays 3 words off because its else branch compiles to
`ori $v0,$zero,0` hoisted into the branch delay slot, where the target has a
direct `return 0` at a merged epilogue; `func_00001224` (23 instructions) is
14 words off. Neither `-Xsched` nor `-Xbranchless`/`-Xmopt`/`-Xflow`/`-Xreg`/
`-Xdeadstore`/`-Xxopt` changes either result.

A second destructor family resists for a different reason.  The 16
deleting destructors with a virtual base (`0xD060`, `0x252EC` and their
copies) load a vtable field, adjust `this`, and call through `vt+12`, but
the target also contains a null test on a register that cannot be null
there (a second `beq` on `this`, or a second `beql` on the loaded
pointer).  Our front end folds that check away, so the group stays a few
words short.  The surrounding vtable store and member-destructor calls do
match; only the dead check blocks it.

The larger member-guard destructors (`0x6760`, `0x57F4`) have the same
problem in a different form: they branch on the *address* of a member
(`addiu $a0,$s1,0x3C; beq $a0,$zero`) before loading it.  That address is
never null, so a normal C front end deletes the branch, and no source
shape tried reproduces it.

The corpus is now 41/41:

```
$ python tools/corpus.py
...
00004D5C  PASS  -O2 -Xsched=1
00004DB4  PASS  -O2
00004DBC  PASS  -O2
00004DC4  PASS  -O2
...
00003370  PASS  -O2
41 passed, 0 failed of 41
```

The 13 table and string getters added in the same pass all need the default
scheduler (`-Xsched=1` leaves 2 instructions reordered). They sit at
`0x1AFC`–`0x1F18`, roughly 80 KB before `0x4D5C`, so the two scheduler
levels now have a clear geographic split: the early table-getter run wants
level 2, the mid-file loop wants level 1. That is consistent with a per-object
or per-source-file setting, but a second level-1 function outside `0x4Dxx`
would be needed to prove it.

### Stage 5 batches: 119 accessors, 207 leaves and 145 three-instruction leaves

Two shapes cover most of the two-instruction functions, and a handful of
three-instruction shapes cover the next tier.

**Accessors.** A `lw`/`sw`/`lb`/`lbu`/`lh`/`lhu`/`sh`/`sb` at a fixed offset
from `$a0`, with `jr $ra` in the other slot. Scanning all 6,391 functions finds
121 candidates. Writing each as a typed pointer (`int *p`, `unsigned char *p`,
...) matches 119 at `-O2`. The two misses, `func_00094454` (16-bit store at
offset 74) and `func_001313E8` (byte store at offset 45), do not come from this
shape.

**Leaves.** Empty bodies (`jr $ra; nop`, 144 of them), constant returns
(`jr $ra; ori $v0,$zero,K`), `return a + K`, identity (`return p`), float field
loads/stores (`lwc1`/`swc1`) and `return 0.0f` (`mtc1 $zero,$f0`). 207 match.
Nine `return 0` functions encode as `addu $v0,$zero,$zero` rather than `or`;
pspsnc emits `or` for every C spelling tried, so they are left out.

**Three-instruction leaves.** Masked byte stores (`andi $a1,$a1,0xFF; jr; sb`),
chained loads (`lw $a0,0($a0); jr; lw`/`lbu`), absolute word loads and stores
(`lui $a0,HI; jr; lw`/`sw LO($a0)`), `return *p + K`, and two-store setters.
100 match in `src/three.c`.

A second pass adds 45 more: absolute loads/stores whose base is any register,
pointer-to-struct field loads (`lw $a0,4($a0); jr; lw $v0,0xE0($a0)`), stores
through a loaded pointer, two stores in either order, constant and masked
stores, `p[k] == 0` compares, `p[k] != 0` on a `short`, two `swc1` stores, and
two `mtc1` bit-pattern returns written as a `union`. They live in
`src/three_more.c`.

**Four- and five-instruction leaves.** 33 more in `src/four.c`: signed-byte
and `short` setters (a `char`/`short` parameter is sign-extended, then stored),
`float f(signed char *p){ return p[5]; }` (load, `mtc1`, `cvt.s.w`), zero-filled
struct returns that also return the pointer, three-store setters, byte swap
(`p[k] = v; return old`), mask-clearing stores (`p[k] &= ~mask`), flag tests
(`(*(int *)(p + K) & M) != 0`), and global read-modify-write through a symbol.

Seven more small leaves live in `src/misc.c`: a four-word zeroed struct that
returns the pointer, a chained flag test, three global byte setters that return
the old byte, and two float table lookups.

Five more in `src/misc2.c`: three `p[k] &= ~mask` mask-clearing stores and two
`int *f(int **p){ *p = &data_...; return p; }` constant pointer stores.

28 more in `src/five.c`: 16 `int f(void){ return 0; }` stubs (`or $v0,$zero,
$zero`), an argument-passthrough return, six signed-byte setters (the
`sll`/`sra` sign-extension pair then `sb`), three four-word zero-filled structs
that return the pointer, and two single zero-byte stores.

Seven in `src/six.c`: three signed-byte float getters (`lb; mtc1; cvt.s.w`),
three one-bit flag tests that need an explicit `!!` (the compiler knows a mask
of one is already boolean and drops the comparison otherwise), and one store
to a field of a global pointer.

Two in `src/seven.c`: signed-short setters (the `sll`/`sra` 16-bit
sign-extension pair then `sh`).

Seven in `src/eight.c`: a zero store to a struct field, integer parameters
truncated by a `short`/byte store, a global byte cleared, `(x > 0) * 8`, a
second-argument field load, and one stub that only matches at `-O1` (the
constant load comes before `jr`).  `batch.py` now accepts an optional flags
token after the address (`//@ 11FA68 -O1`) so a file can mix levels.

Two more in `src/nine.c`, both `return -1` stubs.  Two in `src/ten.c`: a byte
field set to one (gcc keeps the constant in `$v0` and stores it) and a jump
table address returned as an `int` (only at `-O3`).

Seventeen in `src/eleven.c` are global accesses whose address has no symbol of
its own: the `lui`/`lo` pair is the nearest symbol plus a byte offset, so the
source indexes that symbol (`jtbl_00010C68[4]`, `*(int **)(jtbl_00012680 + 8)`,
`&data_002CF104[0]`).  psp-gcc then allocates the address to `$v1`, as the
target does, and one `lui`/`addiu` store of a data address also matches.

152 in `src/twelve.c` are the same wrapper shape over and over: save `$ra`,
call one function, restore and return.  The callee comes from the `jal`
target, and the delay slot says how the argument is formed:

```c
void func_008728(void){ func_009BCC(); }
void func_0103F4(int *p){ func_00E950(p[8]); }
void func_00ED00(char *p){ func_0F5198(p + 44); }
void func_090B84(int x){ func_1164CC(x, x); }
```

The rest of the file is that pattern with different callees and offsets.

Thirteen in `src/fourteen.c` are the next wrapper family: the argument is built
from the incoming registers instead of the frame.  The delay slot either
narrows a byte and the prologue loads a field (`lw $a0,0($a0)`), or it is a
register shuffle (`addu $a1,$a2,$zero`), a constant (`ori $a1,$zero,1`), or a
`lui`/`addiu` pair for a text address:

```c
void func_02CDE4(int *p, unsigned char v){ func_17782C(p[0], v); }
void func_0E3130(int a, int b){ func_0E30E4(a, b, 3); }
void func_0E314C(int a){ func_0E316C(a, 0x1E820); }
```

Eleven in `src/sixteen.c` guard a call on a loaded pointer field: the first
instruction is `lw $a0,off($a0)`, then a branch skips the `jal` when it is null.
The C is the obvious null test:

```c
void func_0062B4(int *p){ int *q=*(int **)((char *)p + 80); if (q) func_0116C8(q); }
void func_07844C(int *p){ int *q=*(int **)((char *)p + 0); if (q) func_078F20(q); }
```

Ten in `src/seventeen.c` are small field helpers: a bit or non-zero test on a
field of a pointer field, a three-word initialiser that returns its argument,
and a three-float copy (the only `lwc1`/`swc1` functions so far):

```c
int func_0DEE1C(int **p){ return (*(int *)((char *)*(int **)p + 1048) & 0x10) != 0; }
int *func_0EEE48(int *p){ p[2]=(int)data_002EB9D0; p[0]=0; p[1]=0; return p; }
void func_11652C(float *d, float *s){ d[12]=s[0]; d[13]=s[1]; d[14]=s[2]; }
```

Fourteen in `src/eighteen.c` are straight call sequences: two or three calls
in a row, two calls that forward the first argument through a saved register,
and a null-guarded call that also narrows a byte argument:

```c
void func_024EE0(int a){ func_02451C(a); func_02487C(a); }
void func_032BBC(void){ func_02F768(); func_032824(); }
void func_026BE4(int **p, unsigned char v){ int *q=*p; if (q) func_0F5070(q, v); }
```

Eight in `src/nineteen.c` are the same half-scale helper: call
`func_0E6C3C`, convert the int result to float, multiply by `0.5f`, truncate
back to int.  They are the first functions that use the FPU arithmetic
instructions (`cvt.s.w`, `mul.s`, `trunc.w.s`):

```c
int func_0149E8(void){ return (int)((float)func_0E6C3C() * 0.5f); }
```

Thirty-four in `src/twenty.c` are deleting destructors, which is what a lot of
the binary turns out to be.  Every one has the same frame: `if (this)` runs the
base and member destructors, then `if (flag & 1)` calls the deallocator.  The
body statements are read straight off the instruction stream: calls with the
object pointer, calls with a pointer plus a constant, and stores of a vtable
address:

```c
void func_005430(int *p,int flag){ if(p){ func_004D5C(p); if(flag&1) func_0E6A08(p); } }
void func_00EA30(int *p,int flag){ if(p){ func_00EC6C(p); func_0F4C48((char *)p+44, 2); if(flag&1) func_0E6A08(p); } }
void func_172154(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EA8F0; func_013734(p, 0); if(flag&1) func_0E6A08(p); } }
```

Seventeen in `src/twentyone.c` are two-call wrappers: a helper gets a field
of the object, then a second call gets the object plus that same field as its
fifth argument (`$t0`):

```c
void func_1EE334(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }
```

Four in `src/twentytwo.c` are guarded releases: if a field is set, hand it to a
freeing helper and clear it together with the next word:

```c
void func_015404(int **p){ if(p[0]){ func_0E6A2C(p[0]); p[0]=0; p[1]=0; } }
```

Twenty in `src/vdtor.c` and `src/vdtor2.c` are guarded deleting destructors:
a null test, a vtable store, then a conditional deallocator call:

```c
void func_0004E8(int *p,int flag){ if(p){ p[1]=0x2EA780; if(flag&1) func_0E6A08(p); } }
```

Nine in `src/twentythree.c` are single-call wrappers that adjust the first
argument (an offset, a field load or a vtable address):

```c
void func_024074(int *p){ func_027304((char*)p+0x38,4); }
```

Six in `src/vcall.c` are guarded virtual calls: a field is tested, then the
function at `(vtable+0x10)[1]` runs with an adjusted `this`:

```c
void func_167F30(int *p){ int *q=*(int**)((char*)p+44); if(q){ int *v=(int*)(*(int*)((char*)q+40)+16); ((void(*)(char*))v[1])((char*)q+*(short*)v); } }
```

Six in `src/stateinit.c` reset a state machine: report the active state, take a
value, clear the state, zero a buffer, then set the next state:

```c
void func_0E0C44(int *p){ if(p[2]) func_0E6C4C(0,(char*)0x2A538A); int r=func_1F78A0(); p[2]=0; func_0FDF7C((char*)p+0xC,0,0x200); p[2]=0x4; func_1F78D0(r); }
```

Ten in `src/tablelookup.c` validate an index, assert the entry's id, and
return one of its words:

```c
int func_0C3DAC(int i){ int r; if(i>=0&&i<0x6A){ int *e=(int*)(0x2E28DC+i*12); func_0E6C4C(i==e[2],(char*)0x295DEE); r=e[1]; } else { func_0E6C4C(0,(char*)0x295DEE); r=0x16; } return r; }
```

Five in `src/misc3.c` are one-offs: a masked tail call, an unguarded virtual
call, a save/restore around a library call, and two constructors that install a
vtable address (`p[7]=(int)jtbl_000010C0`).

Five in `src/assertrange.c` report that a value is non-negative and then below a
bound, against the same message string. Five in `src/modtable.c` build a
two-entry constant table on the stack and index it with the low bit of a helper
result. Three in `src/loadresult.c` clear a shared slot, call a variant, then
copy the slot out when the call returns -1. Four in `src/emitcall.c` are
five/six-argument call pairs; the sixth argument travels in `$t1`, so it looks
like a dead load.

Thirty-one in `src/gcc1.c`-`src/gcc3.c` need psp-gcc 3.3.3 instead of `pspsnc`:
13 constant returns (`addiu $v0,$zero,K`), four guarded stores (`beq`+`nop`
with `-fno-delayed-branch`), seven globals (`$v1` address temporary, `-O3` for
a store and `-O2` for a load), and six `long long` loads with the low word
first.

`src/accessors.c`, `src/leaves.c`, `src/three.c`, `src/three_more.c`,
`src/four.c`, `src/misc.c`, `src/misc2.c`, `src/five.c`, `src/six.c`,
`src/seven.c`, `src/eight.c`, `src/nine.c`, `src/ten.c`, `src/eleven.c`,
`src/twelve.c`, `src/thirteen.c`, `src/fourteen.c`, `src/sixteen.c`,
`src/seventeen.c`, `src/eighteen.c`, `src/nineteen.c`, `src/twenty.c`,
`src/twentyone.c`, `src/twentytwo.c`, `src/twentythree.c`, `src/vdtor.c`,
`src/vdtor2.c`, `src/vcall.c`, `src/stateinit.c`, `src/tablelookup.c`,
`src/assertrange.c`, `src/modtable.c`, `src/loadresult.c`, `src/emitcall.c`,
`src/misc3.c`, `src/gcc1.c`, `src/gcc2.c` and `src/gcc3.c` hold the
functions, one per `//@ XXXXXX` marker,
and `tools/batch.py` compiles each on its own so they cannot affect each other:

```
$ python tools/batch.py src/accessors.c
119 passed, 0 failed of 119
$ python tools/batch.py src/leaves.c
207 passed, 0 failed of 207
$ python tools/batch.py src/three.c
100 passed, 0 failed of 100
$ python tools/batch.py src/three_more.c
45 passed, 0 failed of 45
$ python tools/batch.py src/four.c
33 passed, 0 failed of 33
$ python tools/batch.py src/misc.c
7 passed, 0 failed of 7
$ python tools/batch.py src/misc2.c
5 passed, 0 failed of 5
$ python tools/batch.py src/five.c
28 passed, 0 failed of 28
$ python tools/batch.py src/six.c
7 passed, 0 failed of 7
$ python tools/batch.py src/seven.c
2 passed, 0 failed of 2
$ python tools/batch.py src/eight.c
7 passed, 0 failed of 7
$ python tools/batch.py src/gcc1.c --compiler gcc-raw
13 passed, 0 failed of 13
$ python tools/batch.py src/gcc2.c --compiler gcc-raw --flags "-O2 -fno-delayed-branch"
4 passed, 0 failed of 4
$ python tools/batch.py src/gcc3.c --compiler gcc-raw
13 passed, 0 failed of 13
$ python tools/batch.py src/ten.c --compiler gcc-raw
2 passed, 0 failed of 2
$ python tools/batch.py src/eleven.c --compiler gcc-raw
17 passed, 0 failed of 17
$ python tools/batch.py src/twelve.c
152 passed, 0 failed of 152
$ python tools/batch.py src/thirteen.c
2 passed, 0 failed of 2
$ python tools/batch.py src/fourteen.c
13 passed, 0 failed of 13
$ python tools/batch.py src/sixteen.c
11 passed, 0 failed of 11
$ python tools/batch.py src/seventeen.c
10 passed, 0 failed of 10
$ python tools/batch.py src/eighteen.c
14 passed, 0 failed of 14
$ python tools/batch.py src/nineteen.c
8 passed, 0 failed of 8
$ python tools/batch.py src/twenty.c
34 passed, 0 failed of 34
$ python tools/batch.py src/twentyone.c
17 passed, 0 failed of 17
$ python tools/batch.py src/twentytwo.c
4 passed, 0 failed of 4
$ python tools/batch.py src/vdtor.c
14 passed, 0 failed of 14
$ python tools/batch.py src/vdtor2.c
6 passed, 0 failed of 6
$ python tools/batch.py src/twentythree.c
9 passed, 0 failed of 9
$ python tools/batch.py src/vcall.c
6 passed, 0 failed of 6
$ python tools/batch.py src/stateinit.c
6 passed, 0 failed of 6
$ python tools/batch.py src/tablelookup.c
10 passed, 0 failed of 10
$ python tools/batch.py src/assertrange.c
5 passed, 0 failed of 5
$ python tools/batch.py src/modtable.c
5 passed, 0 failed of 5
$ python tools/batch.py src/loadresult.c
3 passed, 0 failed of 3
$ python tools/batch.py src/emitcall.c
4 passed, 0 failed of 4
$ python tools/batch.py src/misc3.c
217 passed, 0 failed of 217
$ python tools/batch.py src/gccold.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as
18 passed, 0 failed of 18
$ python tools/batch.py src/gccold2.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as
17 passed, 0 failed of 17
$ python tools/batch.py src/misc4.c
2 passed, 0 failed of 2
$ python tools/batch.py src/gccold3.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as
189 passed, 0 failed of 189
```

That is **1415 unique functions** matched byte for byte: 1388 markers across
`src/*.c` (119 accessors, 207 leaves, 145 three-instruction leaves, 33
four/five-instruction leaves, 7 misc, 5 misc2, 28 five, 7 six, 2 seven, 7 eight,
2 nine, 2 ten, 17 eleven, 152 twelve, 2 thirteen, 13 fourteen, 11 sixteen,
10 seventeen, 14 eighteen, 8 nineteen, 34 twenty, 17 twentyone, 4 twentytwo,
9 twentythree, 14 vdtor, 6 vdtor2, 6 vcall, 6 stateinit, 10 tablelookup,
5 assertrange, 5 modtable, 3 loadresult, 4 emitcall, 217 misc3, 13 gcc1, 4 gcc2,
14 gcc3, 18 gccold, 17 gccold2, 2 misc4, 189 gccold3) plus 27
curated probes that are not repeated in a source file.

The last 255 are the psp-gcc 3.3.3 half of the binary: 13 constant returns
(`addiu $v0,$zero,K`), four guarded stores (`beq`+`nop`), 13 globals /
`long long` loads (`$v1` address temporary, low word first), and 224 functions
that only match when the 2004 `psp-as` turns moves into `addu rd,rs,$zero`.
Each entry records its own optimization level after the address, so a file can
mix `-O2` and `-O3`.

Still unmatched and understood: `signed char` zero returns coded as `sll
$a0,$zero,24; sra $v0,$a0,24` (13), four `memset`-then-store initialisers whose
base `lui` sits in `$v1` instead of `$a0` (two words off), one wrapper with a
`lui`/`addu` order swap, a six-function setter family (`1514EC`, `151534`,
`15157C`, `15164C`, `1501BC`, `1503BC`) whose target keeps `addu a0,$zero,$zero`
on the branch-taken path where gcc proves `$a0` is already zero, and the `-O2`
branch-likely/`jr` delay-slot pair families. Each was tried with both compilers
and several flag sets; the notes stay here so a later pass does not repeat the
search.

A recurring scheduling family is also unmatched: `019A48` and `019F10` (and
`001E20`, five words) need the constant load to stay *after* the preceding zero
stores, while `-Xsched=0` — which fixes exactly that ordering — then leaves the
`jr` delay slot unfilled, costing two words at the tail instead. The target
toolchain (a slightly different snc build than 1.2.7503.0) evidently scheduled
the branch delay slot while still refusing to hoist the constants. `0D2AE8`
(two words), `0DF1E0` (four words) and `0F2AAC` (three words) are later members
of the same family: the first wants `sb $zero` before `li $a1,1`, the second
wants the boolean return folded to `andi`+`sltu` after the store instead of a
`li`/branch pair, and the third wants the successor value incremented after
the first flag store rather than precomputed in a second register. A few
`functions.txt` boundaries are not standalone entries at all (`104A50` and
`10B1E0` are epilogue fragments, and `10531C`-`105378` are four 28-byte
argument-shuffle
blocks with no stack prologue; the 24-byte blocks at `105614` and
`10570C`-`105754` and `1129FC`-`112A50` are the same shape), so no ordinary
C function can
reproduce them. The `115814`-`115F80` block is VFPU code (shown by the
disassembler as `lwc2`/`sdc2`/`lld`); scalar C does not emit those encodings.

Two getter/setter pairs (`0490C8`, `04942C`) show the reverse: the target adds
`0x10000` with `lui`+`addu` and folds the remaining `-0x5444`/`-0x543C` into the
load offset, where snc folds the whole displacement into `ori 0xABBC` and uses
offset 0. Same address, two words off.

A second gcc family is visible but not reproducible: `13F0F0`,
`1306E4`, `14DD68`, `12D1EC`, `134D8C`, `14F254` and `14CADC` are structurally
gcc but allocate scratch temporaries to `$a1`/`$a2` (and hoist a global load
above the prologue) where psp-gcc 3.3.3 always picks `$v0`/`$v1`. No 3.3.3 flag
combination reproduces it, so these likely come from an older GCC revision
(2.95-era PSP SDK); they are two to five words off and left unmatched.
`134F34` is a near member of that family (five words): the target's `bnel`
delay slot carries the zero store and falls through into the one store with
no intervening `jr`, where psp-gcc 3.3.3 inserts the `jr` first. The global
pair setters `1302C4` / `130A14` are the same shape in miniature: the target
puts the first `lui` in `$a2` (in the `beq` delay slot) and re-`lui`s in the
else arm instead of merging, where 3.3.3 picks `$v0`/`$v1` and merges. The
counter/memset triples `1370A0`/`137100` and `1372BC` are two words off on
the same theme: their buffers (`0xB390`, `0xB810`) have no symbol, and every
anchor tried — numeric cast (`ori`), neighbouring-symbol offsets either way
— splits `lui`/`addiu` differently from the target's `lui $v1,0xB` +
`addiu $a0,$v1,0x390`/`0x810`.

---

## Layout

```
tools/prx.py       ELF/PRX container model: parse, dump, rebuild, relocations
tools/split.py     .text -> asm/text.s (linear, pseudo-instructions disabled)
tools/check.py     byte comparison with a first-difference report
tools/symbols.py   symbol map and function boundaries
tools/verify.py    runs G1 and G2 end to end
tools/match.py     compile one C function and compare it with the target
tools/corpus.py    the curated Stage 4 regression set (41 functions)
tools/batch.py     compile a file of `//@ XXXXXX`-marked functions one by one
                   (`--compiler snc|gcc|gcc-raw`, per-entry flags after the address)
tools/progress.py  matched functions and .text bytes as percentages
tools/normli.py    rewrite psp-gcc's `li` to the encoding the target uses
config/sections.json   frozen description of the 55 sections + module/stub data
config/functions.txt   6,391 function boundaries (start, size)
config/symbols.txt     52,101 symbols, derived from relocations and strings
asm/               generated by split.py (gitignored)
build/             generated output (gitignored)
src/               reconstructed C (matched functions and probe files)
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
* psp-gcc 3.3.3 for the minority of functions SN Systems cannot reproduce:
  the `psp-gcc` 1.3.1 tarball from
  [decompme/compilers](https://github.com/decompme/compilers/releases/download/compilers/psp-gcc_1.3.1.tar.gz),
  unpacked so that `/opt/psp-gcc/1.3.1/bin/psp-gcc` exists. Override with
  `PSP_GCC`.
* On Windows the assembler is invoked through WSL (`Ubuntu-24.04`, root).
  Override with `PSP_WSL_DISTRO`, `PSP_WSL_USER`, `PSP_AS`, `PSP_OBJCOPY`,
  and `PSP_CC` (`snc` default, `gcc` for psp-gcc with `li` rewritten to `ori`,
  `gcc-raw` for psp-gcc with the assembler's own `li` choice).

## Usage

```bash
cp /path/to/decrypted/EBOOT.BIN pkon.elf   # 4,019,632-byte ELF, not committed
python tools/prx.py info pkon.elf          # section/import report
python tools/verify.py --split             # G1 + G2
python tools/corpus.py                     # regression: expect 41/41
python tools/progress.py                   # matched functions and bytes
python tools/batch.py src/accessors.c      # batch: expect 119/119
python tools/batch.py src/leaves.c         # batch: expect 207/207
python tools/batch.py src/three.c          # batch: expect 100/100
python tools/batch.py src/three_more.c     # batch: expect 45/45
python tools/batch.py src/four.c           # batch: expect 33/33
python tools/batch.py src/misc.c           # batch: expect 7/7
python tools/batch.py src/misc2.c          # batch: expect 5/5
python tools/batch.py src/five.c           # batch: expect 28/28
python tools/batch.py src/six.c            # batch: expect 7/7
python tools/batch.py src/seven.c          # batch: expect 2/2
python tools/batch.py src/eight.c          # batch: expect 7/7
python tools/batch.py src/nine.c           # batch: expect 2/2
python tools/batch.py src/gcc1.c --compiler gcc-raw                        # 13/13
python tools/batch.py src/gcc2.c --compiler gcc-raw --flags "-O2 -fno-delayed-branch"  # 4/4
python tools/batch.py src/gcc3.c --compiler gcc-raw                        # 13/13
python tools/batch.py src/ten.c --compiler gcc-raw                         # 2/2
python tools/batch.py src/eleven.c --compiler gcc-raw                      # 17/17
python tools/batch.py src/twelve.c                                         # 152/152
python tools/batch.py src/thirteen.c                                       # 2/2
python tools/batch.py src/fourteen.c                                       # 13/13
python tools/batch.py src/sixteen.c                                        # 11/11
python tools/batch.py src/seventeen.c                                      # 10/10
python tools/batch.py src/eighteen.c                                       # 14/14
python tools/batch.py src/nineteen.c                                       # 8/8
python tools/batch.py src/twenty.c                                         # 34/34
python tools/batch.py src/twentyone.c                                      # 17/17
python tools/batch.py src/twentytwo.c                                      # 4/4
python tools/batch.py src/vdtor.c                                          # 14/14
python tools/batch.py src/vdtor2.c                                         # 6/6
python tools/batch.py src/twentythree.c                                    # 9/9
python tools/batch.py src/vcall.c                                          # 6/6
python tools/batch.py src/stateinit.c                                      # 6/6
python tools/batch.py src/tablelookup.c                                    # 10/10
python tools/batch.py src/assertrange.c                                    # 5/5
python tools/batch.py src/modtable.c                                       # 5/5
python tools/batch.py src/loadresult.c                                     # 3/3
python tools/batch.py src/emitcall.c                                       # 4/4
python tools/batch.py src/misc3.c                                          # 5/5
python tools/batch.py src/gccold.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as   # 18/18
python tools/batch.py src/gccold2.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as  # 17/17
python tools/batch.py src/misc4.c                                          # 2/2
python tools/batch.py src/gccold3.c --compiler gcc-raw --assembler /opt/psp-gcc/1.3.1/bin/psp-as  # 189/189
python tools/match.py 0x00004D5C src/probe_04D5C.c --all --show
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
| 4 | Compiler identification and first matched functions: **SN Systems `pspsnc` 1.2.7503.0**, `-O2 -G0`; 41/41 probe functions byte-identical | done |
| 5 | Scale up, subsystem by subsystem. 1415 functions matched byte for byte: 41 curated probes, 119 pattern-batched accessors, 207 two-instruction leaves, 145 three-instruction leaves, 33 four/five-instruction leaves, 7 misc, 5 misc2, 28 five-instruction leaves, 7 six-instruction leaves, 2 seven-instruction leaves, 7 eight-instruction leaves, 152 framed-call wrappers, 13 register/constant-argument wrappers, 11 guarded calls, 10 field helpers, 14 call sequences, 8 half-scale helpers, 34 deleting destructors, 17 five-argument wrappers, 4 guarded releases, 20 guarded deleting destructors, 9 adjusted-argument wrappers, 6 guarded virtual calls, 6 state resets, 10 table lookups, 5 range assertions, 5 modulo-table helpers, 3 result loaders, 4 emit-call pairs, 217 one-off helpers, 189 psp-gcc functions, 18 + 17 + 189 functions from the 2004 `psp-as` family, 2 snc zero-fill wrappers. The scheduler level is recorded per function (`0x4D5C` needs `-Xsched=1`, the `0x1Axx`-`0x1Fxx` getters need the default) | in progress |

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
