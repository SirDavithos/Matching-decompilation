/* Range assertions: report that a value is non-negative, then that it is
 * below a bound, both against the same message string.
 */

extern void func_0E6C4C(unsigned char,char*);

//@ 001FAC -O2
void func_001FAC(int x){ func_0E6C4C(x>=0,(char*)0x269B3D); func_0E6C4C(x<0x5,(char*)0x269B3D); }

//@ 002000 -O2
void func_002000(int x){ func_0E6C4C(x>=0,(char*)0x269B6A); func_0E6C4C(x<0x20,(char*)0x269B6A); }

//@ 002054 -O2
void func_002054(int x){ func_0E6C4C(x>=0,(char*)0x269B95); func_0E6C4C(x<0x8,(char*)0x269B95); }

//@ 0020A8 -O2
void func_0020A8(int x){ func_0E6C4C(x>=0,(char*)0x269BBE); func_0E6C4C(x<0x40,(char*)0x269BBE); }

//@ 0020FC -O2
void func_0020FC(int x){ func_0E6C4C(x>=0,(char*)0x269BF1); func_0E6C4C(x<0x8,(char*)0x269BF1); }
