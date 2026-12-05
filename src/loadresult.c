/* Result-loading helpers: clear a shared slot, call a variant, then copy the
 * slot out when the call reports -1.
 */

extern int func_0FC600(int,int,int);
extern int func_0FC908(int,int,int);
extern int func_0FC9AC(int,int,int);

//@ 103F68 -O2
void func_103F68(int *out,int a,int b,int c){ int *g=(int*)0xA0000; g[0x19D0]=0; int r=func_0FC600(a,b,c); if(r==-1){ int v=g[0x19D0]; if(v) *out=v; } }

//@ 103FC4 -O2
void func_103FC4(int *out,int a,int b,int c){ int *g=(int*)0xA0000; g[0x19D0]=0; int r=func_0FC908(a,b,c); if(r==-1){ int v=g[0x19D0]; if(v) *out=v; } }

//@ 104074 -O2
void func_104074(int *out,int a,int b,int c){ int *g=(int*)0xA0000; g[0x19D0]=0; int r=func_0FC9AC(a,b,c); if(r==-1){ int v=g[0x19D0]; if(v) *out=v; } }
