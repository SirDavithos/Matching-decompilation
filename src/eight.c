/* Two- and three-instruction leftovers: a zero store to a field, an integer
 * parameter truncated by a short/byte store, a global byte cleared, a
 * `> 0` test scaled by eight, a second-argument field load, and one function
 * that only matches at -O1 (the constant load comes before `jr`).
 * `//@` names the address, and an optional second token overrides the flags
 * for tools/batch.py.
 */

extern unsigned char data_002E5680;

//@ 094454
void func_00094454(short *p, int v){ p[37] = v; }

//@ 0EECCC
void func_000EECCC(void){ data_002E5680 = 0; }

//@ 0F5190
void func_000F5190(int *p){ p[0x11] = 0; }

//@ 11FA68 -O1
int func_0011FA68(void){ return 8; }

//@ 1313E8
void func_001313E8(char *p, int v){ p[0x2D] = v; }

//@ 14CC08
int func_0014CC08(int x){ return (x > 0) * 8; }

//@ 156B14
int func_00156B14(int a, int *p){ return p[3]; }
