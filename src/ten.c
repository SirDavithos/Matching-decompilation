/* Two leftovers that only match with psp-gcc 3.3.3: a byte field set to one
 * (gcc keeps the constant in $v0 and stores it) and the address of a jump
 * table returned as an int (only at -O3, where gcc keeps the lui/addiu pair).
 * Verify with: python tools/batch.py src/ten.c --compiler gcc-raw
 */

extern char jtbl_00004C88[];

//@ 1518C0
void func_001518C0(char *p){ p[0x57] = 1; }

//@ 12FD08 -O3
int func_0012FD08(void){ return (int)jtbl_00004C88; }
