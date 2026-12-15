/* One-off helpers: a masked tail call, an unguarded virtual call, a
 * save/restore around a library call, and two constructors that install a
 * vtable address.
 */

extern void func_1C3C4C(void*,int,int,unsigned char);
extern int func_1F78A0(void);
extern void func_1F78D0(int);
extern void func_0CF2E4(void*);
extern char jtbl_000010C0[];
extern char jtbl_00000750[];

//@ 086904 -O2
void func_086904(int **p,int a,int b,unsigned char c){ func_1C3C4C(*p,a,b,c); }

//@ 1C1808 -O2
void func_1C1808(int *p){ int *q=*(int**)((char*)p+0x3C); int *v=(int*)(*(int*)((char*)q+0x34)+0x10); ((void(*)(char*))v[1])((char*)q+*(short*)v); }

//@ 0E127C -O2
void func_0E127C(int *p,int v){ int r=func_1F78A0(); p[0xEFC/4]=v; func_1F78D0(r); }

//@ 1D1290 -O2
int *func_1D1290(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_000010C0; p[8]=0; return p; }

//@ 19CFB8 -O2
int *func_19CFB8(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_00000750; p[8]=0; p[9]=0; return p; }

//@ 000350 -O2
void func_000350(void){ *(char*)0x2D46E0 = 1; }

//@ 0004CC -O2
void *func_0004CC(char *p){ ((void**)p)[1]=(void*)0x2EA780; p[0]=1; return p; }

//@ 000A9C -O2
void *func_000A9C(void **p){ p[0]=(void*)0x2EA790; return p; }

//@ 01163C -O2
void func_01163C(int *p){ p[6]=2; p[9]=0; }

//@ 0159B0 -O2
void *func_0159B0(char *p){ *(int*)p=0; ((int*)p)[1]=0; p[8]=0; return p; }

//@ 019EE4 -O2
void func_019EE4(int *p,int a){ ((char*)p)[8] = (p[1]^a)==0; }
