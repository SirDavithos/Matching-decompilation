/* Framed wrappers whose body is one call with arguments formed from
 * the incoming registers: a field load plus a byte narrowing, a
 * register shuffle, or a constant.  Verified per entry.
 */

//@ 02CDE4
void func_02CDE4(int *p, unsigned char v){ func_17782C(p[0], v); }

//@ 036148
void func_036148(int *p, unsigned char v){ func_1B2000(p[0], v); }

//@ 0401EC
void func_0401EC(int a){ func_04269C(a, 1); }

//@ 048808
void func_048808(int *p, unsigned char v){ func_0F5070(p[0], v); }

//@ 0682B4
void func_0682B4(int a){ func_0687D8(a, 2); }

//@ 0844FC
void func_0844FC(int *p, unsigned char v){ func_0EF69C(p[27], v); }

//@ 0E3130
void func_0E3130(int a, int b){ func_0E30E4(a, b, 3); }

//@ 0E314C
void func_0E314C(int a){ func_0E316C(a, 0x1E820); }

//@ 0E6D0C
void func_0E6D0C(void){ func_15F700(0x1EBE0); }

//@ 0EEC58
void func_0EEC58(void){ func_116688(0x11800); }

//@ 0FCEC8
void func_0FCEC8(int a){ func_0FCF2C(a, 0xFCCCC); }

//@ 15781C
void func_15781C(void){ func_157994(4); }

//@ 157FCC
void func_157FCC(void){ func_157994(9); }
