/* Guarded stores compiled with psp-gcc 3.3.3 and
 * -fno-delayed-branch: plain beq + nop, where pspsnc uses bnel.
 * Verify with: python tools/batch.py src/gcc2.c --compiler gcc-raw --flags "-O2 -fno-delayed-branch"
 */

//@ 07849C
void func_07849C(int **p, int v){ if (*p) (*p)[5] = v; }

//@ 0784B4
void func_0784B4(int **p, int v){ if (*p) (*p)[7] = v; }

//@ 0784CC
void func_0784CC(int **p, int v){ if (*p) (*p)[9] = v; }

//@ 0784E4
void func_0784E4(int **p, int v){ if (*p) (*p)[11] = v; }
