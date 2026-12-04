/* Global accesses whose address has no symbol of its own.  The assembler pair
 * is always "nearest symbol + byte offset", so the C source indexes that
 * symbol; psp-gcc 3.3.3 then keeps the address in $v1 exactly as the target
 * does.  Per-entry flags are recorded after the address.
 * Verify with: python tools/batch.py src/eleven.c --compiler gcc-raw
 */

extern int jtbl_0000CE38[];
extern int ptr_002EA224[];
extern char jtbl_0000FB00[];
extern char data_002CF104[];
extern int jtbl_00010C68[];
extern char jtbl_0001132C[];
extern char data_002D3BA0[];
extern char data_002D3C00[];
extern int jtbl_00012638[];
extern int *jtbl_00012680;

//@ 1331E8 -O3
void func_1331E8(int v){ jtbl_0000CE38[1] = v; }

//@ 13D3B4 -O3
void func_13D3B4(int v){ ptr_002EA224[1] = v; }

//@ 142D00 -O2
void func_142D00(void){ *(void **)(jtbl_0000FB00 + 4) = &data_002CF104[0]; }

//@ 14F248 -O2
int func_14F248(void){ return jtbl_00010C68[1]; }

//@ 14F35C -O2
int func_14F35C(void){ return jtbl_00010C68[5]; }

//@ 14F4F8 -O2
int func_14F4F8(void){ return jtbl_00010C68[6]; }

//@ 14F588 -O2
void func_14F588(int v){ jtbl_00010C68[4] = v; }

//@ 14F748 -O2
void func_14F748(int v){ jtbl_00010C68[2] = v; }

//@ 14F754 -O2
int func_14F754(void){ return jtbl_00010C68[2]; }

//@ 14F7B0 -O2
void func_14F7B0(int v){ jtbl_00010C68[3] = v; }

//@ 14F7BC -O2
int func_14F7BC(void){ return jtbl_00010C68[3]; }

//@ 161DC8 -O2
void func_161DC8(void){ *(void **)(jtbl_0001132C + 12) = &data_002D3BA0[0]; }

//@ 161DDC -O2
void func_161DDC(void){ *(void **)(jtbl_0001132C + 16) = &data_002D3C00[0]; }

//@ 164E28 -O3
void func_164E28(int v){ *(int *)((char *)jtbl_00012680 + 8) = v; }

//@ 164E74 -O3
void func_164E74(int v){ jtbl_00012638[4] = v; }

//@ 165204 -O3
void func_165204(int v){ *(int *)((char *)jtbl_00012680 + 208) = v; }

//@ 165214 -O3
void func_165214(int v){ *(int *)((char *)jtbl_00012680 + 212) = v; }
