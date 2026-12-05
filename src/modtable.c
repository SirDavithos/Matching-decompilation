/* Modulo-indexed local table: a two-entry constant table on the stack,
 * selected by the low bit of a helper's result.
 */

extern int func_0E6D2C(int,int);
extern void func_04BAC8(void*,int);

//@ 04A924 -O2
void func_04A924(int *p){ int t[2]={3,4}; int r=func_0E6D2C(t[0],t[1]); func_04BAC8(p,t[r%2]); }

//@ 04AA20 -O2
void func_04AA20(int *p){ int t[2]={5,6}; int r=func_0E6D2C(t[0],t[1]); func_04BAC8(p,t[r%2]); }

//@ 04AA88 -O2
void func_04AA88(int *p){ int t[2]={7,8}; int r=func_0E6D2C(t[0],t[1]); func_04BAC8(p,t[r%2]); }

//@ 04AAF0 -O2
void func_04AAF0(int *p){ int t[2]={9,0xA}; int r=func_0E6D2C(t[0],t[1]); func_04BAC8(p,t[r%2]); }

//@ 04AB60 -O2
void func_04AB60(int *p){ int t[2]={0xB,0xC}; int r=func_0E6D2C(t[0],t[1]); func_04BAC8(p,t[r%2]); }
