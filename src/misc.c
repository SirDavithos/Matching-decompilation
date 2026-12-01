/* Remaining small leaves found after the batch passes: a four-word zeroed
 * struct that returns the pointer, a chained flag test, global byte setters
 * that return the old byte, and float table lookups.  Verified at -O2; `//@`
 * names the address for tools/batch.py.
 */

extern unsigned char data_002E4E42;
extern unsigned char data_002E4E43;
extern unsigned char data_002E50F0;
extern float data_002E6370[];
extern float data_002E637C[];

//@ 024DEC
int *func_00024DEC(int *p){ p[0]=0; p[2]=0; p[1]=0; p[3]=0; return p; }

//@ 0DEDDC
int func_000DEDDC(char *p){ return (*(int *)(*(int *)p + 0x418) & 0x20) != 0; }

//@ 0E1FB0
unsigned char func_000E1FB0(unsigned char v){ unsigned char o = data_002E4E42; data_002E4E42 = v; return o; }

//@ 0E1FC4
unsigned char func_000E1FC4(unsigned char v){ unsigned char o = data_002E4E43; data_002E4E43 = v; return o; }

//@ 0E6C7C
unsigned char func_000E6C7C(unsigned char v){ unsigned char o = data_002E50F0; data_002E50F0 = v; return o; }

//@ 0F738C
float func_000F738C(int i){ return data_002E6370[i]; }

//@ 0F73A4
float func_000F73A4(int i){ return data_002E637C[i]; }
