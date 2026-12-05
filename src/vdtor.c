/* Guarded deleting destructors: null test, vtable store and a
 * conditional deallocator call. */

//@ 0004E8 -O2
void func_0004E8(int *p,int flag){ if(p){ p[1]=0x2EA780; if(flag&1) func_0E6A08(p); } }

//@ 000AB0 -O2
void func_000AB0(int *p,int flag){ if(p){ p[0]=0x2EA790; if(flag&1) func_0E6A08(p); } }

//@ 000E30 -O2
void func_000E30(int *p,int flag){ if(p){ p[0]=0x2EA7A4; if(flag&1) func_0E6A08(p); } }

//@ 0075C0 -O2 -Xsched=0
void func_0075C0(int *p,int flag){ if(p){ if(flag&1) func_0E6A08(p); } }

//@ 0302F8 -O2
void func_0302F8(int *p,int flag){ if(p){ p[1]=0x2EAD64; if(flag&1) func_0E6A08(p); } }

//@ 0E0878 -O2 -Xsched=0
void func_0E0878(int *p,int flag){ if(p){ if(flag&1) func_0E6A08(p); } }

//@ 0E7AD4 -O2
void func_0E7AD4(int *p,int flag){ if(p){ p[0]=0x2EB838; if(flag&1) func_0E6A08(p); } }

//@ 0EA02C -O2
void func_0EA02C(int *p,int flag){ if(p){ p[9]=0x2EB968; if(flag&1) func_0E6A08(p); } }

//@ 0EC464 -O2
void func_0EC464(int *p,int flag){ if(p){ p[178]=0x2EB978; if(flag&1) func_0E6A08(p); } }

//@ 0EC680 -O2
void func_0EC680(int *p,int flag){ if(p){ p[12]=0x2EB988; if(flag&1) func_0E6A08(p); } }

//@ 0ECD08 -O2
void func_0ECD08(int *p,int flag){ if(p){ p[4]=0x2EB9A8; if(flag&1) func_0E6A08(p); } }

//@ 0F0C14 -O2
void func_0F0C14(int *p,int flag){ if(p){ p[2]=0x2EBA30; if(flag&1) func_0E6A08(p); } }

//@ 0F1BA8 -O2
void func_0F1BA8(int *p,int flag){ if(p){ p[10]=0x2EBA60; if(flag&1) func_0E6A08(p); } }

//@ 0F35C8 -O2
void func_0F35C8(int *p,int flag){ if(p){ p[47]=0x2EBA78; if(flag&1) func_0E6A08(p); } }
