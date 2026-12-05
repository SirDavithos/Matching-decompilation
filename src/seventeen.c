/* Small libm-free helpers: a bit/non-zero test on a field of a pointer
 * field, a three-word initialiser that returns its argument, and a
 * three-float copy.  Verified per entry (all pspsnc).
 */

extern char data_002EB9D0[];
extern char data_002EBA50[];
extern char data_002EBAA0[];

//@ 0DEE1C
int func_0DEE1C(int **p){ return (*(int *)((char *)*(int **)p + 1048) & 0x10) != 0; }

//@ 0DF1CC
int func_0DF1CC(int **p){ return (*(int *)((char *)*(int **)p + 1048) & 0x8) != 0; }

//@ 0EB820
int func_0EB820(int **p){ return *(int *)((char *)*(int **)p + 1560) != 0; }

//@ 0EBF60
int func_0EBF60(int **p){ return *(int *)((char *)*(int **)p + 1576) != 0; }

//@ 0EEE48
int *func_0EEE48(int *p){ p[2]=(int)data_002EB9D0; p[0]=0; p[1]=0; return p; }

//@ 0F181C
int *func_0F181C(int *p){ p[2]=(int)data_002EBA50; p[0]=0; p[1]=0; return p; }

//@ 0F8AF4
int *func_0F8AF4(int *p){ p[2]=(int)data_002EBAA0; p[0]=0; p[1]=0; return p; }

//@ 11652C
void func_11652C(float *d, float *s){ d[12]=s[0]; d[13]=s[1]; d[14]=s[2]; }

//@ 116548
void func_116548(float *d, float *s){ d[12]=s[0]; d[13]=s[1]; d[14]=s[2]; }

//@ 11775C
void func_11775C(float *d, float *s){ d[0]=s[12]; d[1]=s[13]; d[2]=s[14]; }
