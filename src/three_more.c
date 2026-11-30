/* Three-instruction leaves, part two: absolute loads/stores with any
 * base register, chained loads and stores, two stores, masked and constant
 * stores, compares and float stores.  Verified at -O2; `//@` names the
 * address for tools/batch.py.
 */

//@ 019F50
void func_019F50(int **p, int v) { (*p)[9] = v; }

//@ 01AAA8
void func_01AAA8(int **p, int v) { (*p)[10] = v; }

//@ 083DE4
void func_083DE4(char *p) { p[292] = 0x1; }

//@ 086234
void func_086234(int **p, int v) { (*p)[334] = v; }

//@ 086550
void func_086550(int **p, int v) { (*p)[335] = v; }

//@ 0A2530
int func_0A2530(int *p) { return p[4] == 0; }

//@ 0A253C
void func_0A253C(int *p, int v) { p[4] = v & 0xFFFF; }

//@ 0AB9F8
void func_0AB9F8(char *p) { p[15] = 0x1; }

//@ 0CD044
unsigned char func_0CD044(void) { return *(unsigned char *)0x2E46E0; }

//@ 0CFFD8
void func_0CFFD8(int **p, int v) { (*p)[3] = v; }

//@ 0DB678
int func_0DB678(int *p) { return p[0] == 0; }

//@ 0DBB64
void func_0DBB64(int *p) { p[6151] = 0x3; }

//@ 0DEF00
void func_0DEF00(int **p, int v) { (*p)[2127] = v; }

//@ 0E1FA4
unsigned char func_0E1FA4(void) { return *(unsigned char *)0x2E4E41; }

//@ 0E23F4
unsigned char func_0E23F4(void) { return *(unsigned char *)0x2E4E4C; }

//@ 0E6C90
unsigned char func_0E6C90(void) { return *(unsigned char *)0x2E5100; }

//@ 0E6C9C
unsigned char func_0E6C9C(void) { return *(unsigned char *)0x2E50F1; }

//@ 0E6CA8
unsigned char func_0E6CA8(void) { return *(unsigned char *)0x2E5101; }

//@ 0E7734
void func_0E7734(int unused, int *p, int *q) { p[1] = (int)q; q[0] = (int)p; }

//@ 0E81C0
void func_0E81C0(int **p) { (*p)[0] = 0; }

//@ 0EAF70
int func_0EAF70(int *p) { return p[3] & 0x1; }

//@ 0ED650
void func_0ED650(int **p, int v) { (*p)[986] = v; }

//@ 0EE82C
void func_0EE82C(int *p) { p[4] = 0; p[3] = 0; }

//@ 0EF670
void func_0EF670(char *p) { p[73] = 0x1; }

//@ 0F3B7C
void func_0F3B7C(float *p, float a, float b) { p[17] = a; p[18] = b; }

//@ 0F9F50
void func_0F9F50(float *p, float a, float b) { p[25] = a; p[26] = b; }

//@ 10EA20
void func_10EA20(int v) { *(int *)0x2E8ED0 = v; }

//@ 127BA8
void func_127BA8(int *p, int a, int b) { p[3] = b; p[2] = a; }

//@ 12ADF0
void func_12ADF0(int *p, int a, int b) { p[19] = b; p[18] = a; }

//@ 12F610
void func_12F610(int *p) { p[0] = 0; p[1] = 0; }

//@ 14F894
void func_14F894(int *p) { p[1] = 0; p[0] = 0; }

//@ 151698
void func_151698(int *p, int a, int b) { p[24] = b; p[23] = a; }

//@ 153650
void func_153650(int *p) { p[1] = 0; p[0] = 0; }

//@ 1BE0E0
void func_1BE0E0(char *p) { p[333] = 0x1; }

//@ 1BF4C4
void func_1BF4C4(char *p) { p[329] = 0x1; }

//@ 1C0BC0
void func_1C0BC0(char *p) { p[333] = 0x1; }

//@ 0E7D70
struct S{int pad; int *t;}; int func_000E7D70(struct S *s){ return s->t[56]; }

//@ 082D3C
void func_00082D3C(float **p, float v){ (*p)[0x232] = v; }

//@ 0EE550
float func_000EE550(float **p){ return (*p)[1]; }

//@ 1532F4
int func_001532F4(signed char *p){ return p[4] == 0; }

//@ 0EDF38
void func_000EDF38(float *p, float v){ p[0] = v; ((char *)p)[0x28] = 0; }

//@ 11F430
float func_0011F430(int x){ union{int i; float f;}u; u.i = x << 8; return u.f; }

//@ 15CF68
float func_0015CF68(void){ union{int i; float f;}u; u.i = 0x7F800000; return u.f; }

//@ 094270
int func_00094270(short *p){ return p[64] != 0; }

//@ 1613B8
unsigned char func_001613B8(int x, unsigned char *src, int a, int b, int c, int d, unsigned char *dst){ return dst[8] = *src; }
