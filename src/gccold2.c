/* gcc-raw + the 2004 psp-as, with absolute addresses named from
 * config/symbols.txt so `la` becomes the target's `lui`/`addiu` pair.
 * Verify with:
 *   python tools/batch.py src/gccold2.c --compiler gcc-raw \
 *       --assembler /opt/psp-gcc/1.3.1/bin/psp-as
 */

extern void func_0FDF7C(void*, int, int);
extern void func_13A964(int);
extern void func_142B04(int, char*);
extern void func_1F78B0(void*, int, int);
extern void func_1605A0(void*, int, int);
extern void func_1605E8(void*, int, int);
extern void func_16067C(void*, int);
extern void func_165BD0(int, int, int);
extern void func_165E38(int, int);
extern void func_16618C(int, int, int);
extern void func_166234(int, int, int);
extern void func_1662C4(int, int);
extern void func_166508(int, int);
extern char jtbl_000AFD64[];
extern char jtbl_00010264[];
extern char jtbl_000B6D90[];
extern char str_002CF438[];
extern int data_002EA59C;
extern int jtbl_00012680;
extern void *ptr_002EA500;

//@ 14CE68 -O1
int f(int *p){ if(!p) return 0; if(!p[0x9A]) return 0; return p; }

//@ 12AB04 -O1
void f(int *p){ func_13A964(p[1]); *(char*)((char*)p+1)=0; }

//@ 1359FC -O3
void f(void){ func_1F78B0(jtbl_000AFD64, 1, 0); }

//@ 143CA0 -O2
void f(void){ func_142B04(0, str_002CF438); }

//@ 13D488 -O2
void f(int *p){ if(p){ *p=0; func_0FDF7C(p, 0, 0x3C); } }

//@ 1516A4 -O3
int *f(int *p){ func_0FDF7C(p, 0, 0x68); p[15]=data_002EA59C; return p; }

//@ 1441AC -O2
void f(void){ func_0FDF7C(jtbl_00010264, 0, 0x2E0); }

//@ 13D3C0 -O3
void f(void){ func_0FDF7C(jtbl_000B6D90, 0, 0x3C0); }

//@ 145314 -O2
void f(int a){ func_16067C(ptr_002EA500, a); }

//@ 145298 -O2
void f(int a, int b){ func_1605A0(ptr_002EA500, a, b); }

//@ 1452E8 -O2
void f(int a, int b){ func_1605E8(ptr_002EA500, a, b); }

//@ 165418 -O3
void f(int a){ func_166508(jtbl_00012680, a); }

//@ 165224 -O3
void f(int a){ func_165E38(jtbl_00012680, a); }

//@ 1653F0 -O3
void f(int a){ func_1662C4(jtbl_00012680, a); }

//@ 1652F0 -O3
void f(int a, int b){ func_16618C(jtbl_00012680, a, b); }

//@ 165398 -O3
void f(int a, int b){ func_166234(jtbl_00012680, a, b); }

//@ 1650F4 -O3
void f(int a, int b){ func_165BD0(jtbl_00012680, a, b); }
