/* Signed-byte float getters (lb; mtc1; cvt.s.w) and one-bit flag tests
 * that need an explicit `!!` because a mask of one is already boolean.
 * Verified at -O2; `//@` names the address for tools/batch.py.
 */

extern int *ptr_002E8574;

//@ 06DDEC
int func_06DDEC(char *p){ return !!(*(int *)(p + 4) & 0x1); }

//@ 06EC14
int func_06EC14(char *p){ return !!(*(int *)(p + 4) & 0x1); }

//@ 07108C
int func_07108C(char *p){ return !!(*(int *)(p + 8) & 0x1); }

//@ 091748
float func_091748(signed char *p){ return p[6]; }

//@ 094414
float func_094414(signed char *p){ return p[100]; }

//@ 094424
float func_094424(signed char *p){ return p[101]; }

//@ 0FD768
void func_0FD768(int v){ *(int *)((char *)ptr_002E8574 + 88) = v; }
