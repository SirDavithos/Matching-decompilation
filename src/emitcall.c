/* Five- and six-argument call pairs sharing one object field.  The sixth
 * argument travels in $t1 under the PSP EABI, so it looks like a dead load.
 */

extern void func_0FA494(void*,int,int);
extern void func_1BC490(void*,int,int,int,int,int);
extern void func_1BEA9C(void*,int,int,int,int,int);

//@ 1BD368 -O2
void func_1BD368(int *p){ func_0FA494((void*)p[0x154/4],0x25,0); int t=p[0x154/4]; func_1BC490(p,*(int*)0x27D5B8,6,4,0x90,t); }

//@ 1BDB6C -O2
void func_1BDB6C(int *p){ func_0FA494((void*)p[0x154/4],0x87,0); int t=p[0x154/4]; func_1BC490(p,*(int*)0x27D600,8,4,0x90,t); }

//@ 1BE024 -O2
void func_1BE024(int *p){ func_0FA494((void*)p[0x154/4],0x86,0); int t=p[0x154/4]; func_1BC490(p,*(int*)0x27D600,6,4,0x90,t); }

//@ 1BF178 -O2
void func_1BF178(int *p){ func_0FA494((void*)p[0x14C/4],0x2D,0); int t=p[0x14C/4]; func_1BEA9C(p,*(int*)0x27D7CC,3,1,0x90,t); }
