/* Constant-return stubs compiled with psp-gcc 3.3.3 (`li` then the
 * assembler's `addiu`), which SN Systems would encode as `ori`.
 * Verify with: python tools/batch.py src/gcc1.c --compiler gcc-raw
 */

//@ 0FCAE4
int func_0FCAE4(void){ return 1; }

//@ 133168
int func_133168(void){ return 2048; }

//@ 143C98
int func_143C98(void){ return 2048; }

//@ 14E058
int func_14E058(void){ return 56; }

//@ 155604
int func_155604(void){ return 2; }

//@ 15562C
int func_15562C(void){ return 2; }

//@ 155654
int func_155654(void){ return 5; }

//@ 155688
int func_155688(void){ return 4; }

//@ 156AFC
int func_156AFC(void){ return 1; }

//@ 156B04
int func_156B04(void){ return 2; }

//@ 156B0C
int func_156B0C(void){ return 3; }

//@ 156B1C
int func_156B1C(void){ return 4; }

//@ 1620B0
int func_1620B0(void){ return 24; }
