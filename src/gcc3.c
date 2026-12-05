/* Globals and 64-bit loads compiled with psp-gcc 3.3.3, which keeps the
 * address in $v1 and loads a `long long` low-word first.  Per-entry flags
 * are recorded after the address.
 * Verify with: python tools/batch.py src/gcc3.c --compiler gcc-raw
 */

extern int jtbl_000048A0;
extern int jtbl_0000CE38;
extern int jtbl_00010C4C;
extern int data_002EA590;
extern int jtbl_00010C54;
extern int data_002EA5A0;
extern void func_139400(void*);

//@ 129D44 -O3
void func_129D44(int v){ jtbl_000048A0 = v; }

//@ 1331DC -O3
void func_1331DC(int v){ jtbl_0000CE38 = v; }

//@ 14DDA0 -O2
int func_14DDA0(void){ return jtbl_00010C4C; }

//@ 14EFA8 -O2
int func_14EFA8(void){ return data_002EA590; }

//@ 14F1C4 -O2
int func_14F1C4(void){ return jtbl_00010C54; }

//@ 1555E4 -O2
long long func_1555E4(int *p){ return *(long long *)(p + 2); }

//@ 1555F0 -O2
long long func_1555F0(int *p){ return *(long long *)(p + 4); }

//@ 155698 -O2
long long func_155698(int *p){ return *(long long *)(p + 10); }

//@ 1556A4 -O2
long long func_1556A4(int *p){ return *(long long *)(p + 12); }

//@ 1556B0 -O2
long long func_1556B0(int *p){ return *(long long *)(p + 14); }

//@ 1556BC -O2
long long func_1556BC(int *p){ return *(long long *)(p + 16); }

//@ 155C98 -O2
int func_155C98(void){ return data_002EA5A0; }

//@ 155CA4 -O2
void func_155CA4(int v){ data_002EA5A0 = v; }

//@ 12AA64 -O2
void func_12AA64(int *p,int v){ p[2]=v; func_139400((void*)p[1]); }
