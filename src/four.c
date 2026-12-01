/* Four- and five-instruction leaves: signed-byte and short setters,
 * float conversion of a byte field, zero-filled struct returns, three-store
 * setters, byte swap setters, mask-clearing stores and global
 * read-modify-write.  Verified at -O2; `//@` names the address for
 * tools/batch.py.
 */

extern int data_002DBF28;
extern int data_002E5188;
extern unsigned char data_002E4E40;

//@ 0156D4
int *func_0156D4(int *p){ p[0]=0; p[1]=0; return p; }

//@ 019138
int *func_019138(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 026CE4
int *func_026CE4(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 0271E8
int *func_0271E8(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 02C160
int func_02C160(char *p){ return (*(int *)(p + 4) & 0x8) != 0; }

//@ 0361B8
void func_0361B8(unsigned char **p, unsigned char v){ (*p)[15] = v; }

//@ 0493DC
int func_0493DC(char *p){ return (*(int *)(p + 16) & 0x2) != 0; }

//@ 0493F0
int func_0493F0(char *p){ return (*(int *)(p + 16) & 0x4) != 0; }

//@ 049404
int func_049404(char *p){ return (*(int *)(p + 16) & 0x8) != 0; }

//@ 049418
int func_049418(char *p){ return (*(int *)(p + 16) & 0x10) != 0; }

//@ 058488
int *func_058488(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 06DE00
int func_06DE00(char *p){ return (*(int *)(p + 4) & 0x2) != 0; }

//@ 06EC28
int func_06EC28(char *p){ return (*(int *)(p + 4) & 0x4) != 0; }

//@ 06EC3C
int func_06EC3C(char *p){ return (*(int *)(p + 4) & 0x2) != 0; }

//@ 06EC50
int func_06EC50(char *p){ return (*(int *)(p + 4) & 0x8) != 0; }

//@ 06FB6C
int func_06FB6C(char *p){ return (*(int *)(p + 4) & 0x2) != 0; }

//@ 06FB80
int func_06FB80(char *p){ return (*(int *)(p + 4) & 0x4) != 0; }

//@ 06FB94
int func_06FB94(char *p){ return (*(int *)(p + 4) & 0x8) != 0; }

//@ 06FBA8
int func_06FBA8(char *p){ return (*(int *)(p + 4) & 0x10) != 0; }

//@ 0710A0
int func_0710A0(char *p){ return (*(int *)(p + 8) & 0x4) != 0; }

//@ 0710B4
int func_0710B4(char *p){ return (*(int *)(p + 8) & 0x2) != 0; }

//@ 0710C8
int func_0710C8(char *p){ return (*(int *)(p + 8) & 0x8) != 0; }

//@ 0732CC
int *func_0732CC(int *p){ p[0]=0; p[1]=0; return p; }

//@ 088D60
int func_00088D60(int a, int v){ int o = data_002DBF28; data_002DBF28 = v; return o; }

//@ 091600
void func_00091600(char *p, char v){ p[4] = v; }

//@ 091738
float func_00091738(signed char *p){ return p[5]; }

//@ 094250
void func_00094250(short *p, short v){ p[64] = v; }

//@ 0E1F90
unsigned char func_000E1F90(unsigned char v){ unsigned char o = data_002E4E40; data_002E4E40 = v; return o; }

//@ 0E6764
void func_0E6764(unsigned char **p, unsigned char v){ (*p)[0] = v; }

//@ 0E8FFC
int func_000E8FFC(int v){ int o = data_002E5188; data_002E5188 = v; return o; }

//@ 0EA1F0
void func_0EA1F0(int *p){ p[2]=0; p[4]=0; p[3]=0; }

//@ 0EC2E8
void func_0EC2E8(int *p, int a, int b, int c){ p[29]=a; p[30]=b; p[31]=c; }

//@ 13D534
void func_13D534(int *p){ p[11]=0; p[3]=0; p[10]=0; }
