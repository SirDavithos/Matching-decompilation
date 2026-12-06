/* Functions from the psp-gcc 3.3.3 toolchain assembled by its own 2004
 * psp-as, which encodes a register move as `addu rd,rs,$zero` (the newer
 * pspdev assembler emits `or`).  That assembler also rejects redefining a
 * name from config/symbols.txt, so the compiled function is always `f`.
 * Verify with:
 *   python tools/batch.py src/gccold.c --compiler gcc-raw \
 *       --assembler /opt/psp-gcc/1.3.1/bin/psp-as
 */

extern void func_1287AC(void*);
extern void func_127F88(void*);
extern void func_1287C8(void);

//@ 129F0C -O1
int f(void){ return 0; }

//@ 129FCC -O1
int f(void){ return 0; }

//@ 143DAC -O1
int f(void){ return 0; }

//@ 144FEC -O1
int f(void){ return 0; }

//@ 145098 -O1
int f(void){ return 0; }

//@ 14BF80 -O1
int f(void){ return 0; }

//@ 156AF4 -O1
int f(void){ return 0; }

//@ 15762C -O1
int f(void){ return 0; }

//@ 157634 -O1
int f(void){ return 0; }

//@ 160388 -O1
void *f(void *p){ return p; }

//@ 14EDA4 -O2
int f(int a, int *p){ p[0] = a; return 0; }

//@ 14ED7C -O1
int f(int a, int *p){ p[0] = 1; return 0; }

//@ 0FCAD4 -O3
int f(int a, int *p){ p[1] = 0x2000; return 0; }

//@ 14F884 -O1
int *f(int *p){ p[0] = 0; p[1] = 0; return p; }

//@ 128A90 -O2
void f(void *p){ func_1287AC(p); func_127F88(p); func_1287C8(); }

//@ 1368B8 -O1
int f(int *p){ if(!p) return 0; return p[1]; }

//@ 13A7DC -O1
int f(int *p){ if(!p) return 0; return p[11]; }

//@ 149CE8 -O1
int f(int *p){ if(!p) return 0; return p[0] != 0; }
