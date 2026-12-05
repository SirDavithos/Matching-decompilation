/* Single-call wrappers that adjust the first argument, plus a few
 * field-store helpers.  All verified at -O2 with pspsnc.
 */
extern char jtbl_00000230[];

//@ 01E228
void func_01E228(int *p,int v){ func_01FFE8((char*)p+8,(short)v); }

//@ 01F750
void func_01F750(int *p,int a,int b){ p[0x45]=a; p[0x46]=b; func_0F5064((char*)p+0x90); }

//@ 023EFC
void func_023EFC(int *p,unsigned char v){ func_027C68((char*)p+0x44,v); }

//@ 024074
void func_024074(int *p){ func_027304((char*)p+0x38,4); }

//@ 024094
void func_024094(int *p){ func_027304((char*)p+0x38,3); }

//@ 027C68
void func_027C68(int *p,unsigned char v){ if(p[0]) func_0F507C(p[0],0x59B,v); }

//@ 02CAD8
void func_02CAD8(int *p,int flag){ if(p){ p[0]=(int)jtbl_00000230; if(flag&1) func_0E6A08(p); } }

//@ 030364
void func_030364(int *p){ func_0033F4(*(int*)(*(int*)p+0x18)); }

//@ 045860
void func_045860(int *p,unsigned char v){ *((char*)p+0xC)=v; func_045880(p,v); }
