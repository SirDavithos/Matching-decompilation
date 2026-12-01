/* Five- and six-instruction leaves: return-zero and return-argument stubs,
 * signed-byte setters (shift pair then store), four-word zero-filled structs
 * that return the pointer, and single zero-byte stores.  Verified at -O2;
 * `//@` names the address for tools/batch.py.
 */

//@ 025B38
int *func_025B38(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; return p; }

//@ 0945D0
void func_0945D0(char *p, signed char v){ p[181] = v; }

//@ 094900
void func_094900(char *p, signed char v){ p[76] = v; }

//@ 094920
void func_094920(char *p, signed char v){ p[182] = v; }

//@ 096970
void func_096970(char *p, signed char v){ p[79] = v; }

//@ 0A2408
void func_0A2408(char *p, signed char v){ p[13] = v; }

//@ 0AB404
void func_0AB404(char *p, signed char v){ p[27] = v; }

//@ 0E705C
int func_0E705C(int a0, int a1){ return a1; }

//@ 0E7B08
int func_0E7B08(void){ return 0; }

//@ 0E7B30
int func_0E7B30(void){ return 0; }

//@ 0E7B38
int func_0E7B38(void){ return 0; }

//@ 0E7B40
int func_0E7B40(void){ return 0; }

//@ 0E7B48
int func_0E7B48(void){ return 0; }

//@ 0E7B50
int func_0E7B50(void){ return 0; }

//@ 0E7B58
int func_0E7B58(void){ return 0; }

//@ 0E7B60
int func_0E7B60(void){ return 0; }

//@ 0E7B68
int func_0E7B68(void){ return 0; }

//@ 0E7B78
int func_0E7B78(void){ return 0; }

//@ 0E7B80
int func_0E7B80(void){ return 0; }

//@ 0EAF08
int *func_0EAF08(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; return p; }

//@ 0EF694
void func_0EF694(char *p){ p[73] = 0; }

//@ 0F5980
int *func_0F5980(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; return p; }

//@ 11F918
int func_11F918(void){ return 0; }

//@ 1393F0
void func_1393F0(char *p){ p[1] = 0; }

//@ 159340
int func_159340(void){ return 0; }

//@ 1C2CEC
int func_1C2CEC(void){ return 0; }

//@ 1CCF90
int func_1CCF90(void){ return 0; }

//@ 1CCF98
int func_1CCF98(void){ return 0; }
