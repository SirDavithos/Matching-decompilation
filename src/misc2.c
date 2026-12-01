/* Mask-clearing stores and constant pointer stores, found after the four.c
 * pass.  Verified at -O2; `//@` names the address for tools/batch.py.
 */

extern int data_002EA7A4;
extern int data_002EB838;

//@ 000E1C
int *func_00000E1C(int **p){ *p = &data_002EA7A4; return p; }

//@ 01FFAC
void func_0001FFAC(int *p, int mask){ p[0] &= ~mask; }

//@ 01FFC0
void func_0001FFC0(int *p, int mask){ p[1] &= ~mask; }

//@ 01FFD4
void func_0001FFD4(int *p, int mask){ p[2] &= ~mask; }

//@ 0E7AC0
int *func_000E7AC0(int **p){ *p = &data_002EB838; return p; }
