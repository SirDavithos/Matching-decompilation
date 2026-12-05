/* Guarded deleting destructors: null test, vtable store and a
 * conditional deallocator call. */
extern char jtbl_00000440[];
extern char jtbl_00000220[];
extern char jtbl_00000838[];

//@ 01FF68 -O2
void func_01FF68(int *p,int flag){ if(p){ if(flag&1) func_0E6A08(p); } }

//@ 02E820 -O2
void func_02E820(int *p,int flag){ if(p){ p[0]=(int)jtbl_00000440; if(flag&1) func_0E6A08(p); } }

//@ 0F0DE8 -O2
void func_0F0DE8(int *p,int flag){ if(p){ if(flag&1) func_0E6A08(p); } }

//@ 0FB994 -O2
void func_0FB994(int *p,int flag){ if(p){ if(flag&1) func_0E6A08(p); } }

//@ 1735B0 -O2
void func_1735B0(int *p,int flag){ if(p){ p[3]=(int)jtbl_00000220; if(flag&1) func_0E6A08(p); } }

//@ 1ADA48 -O2
void func_1ADA48(int *p,int flag){ if(p){ p[49]=(int)jtbl_00000838; if(flag&1) func_0E6A08(p); } }
