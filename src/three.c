/* Three-instruction leaves: masked byte stores, chained loads, absolute
 * loads/stores, two stores, and 'load then add'.  Auto-detected and
 * verified at -O2.  `//@` names the address for tools/batch.py.
 */

extern int jtbl_0000F67C;

//@ 01AA04
void func_01AA04(char *p, unsigned char v) { p[12] = v; }

//@ 01B348
void func_01B348(char *p, unsigned char v) { p[136] = v; }

//@ 026BD8
void func_026BD8(char *p, unsigned char v) { p[12] = v; }

//@ 027C5C
void func_027C5C(char *p, unsigned char v) { p[12] = v; }

//@ 029A14
void func_029A14(char *p, unsigned char v) { p[68] = v; }

//@ 02C328
void func_02C328(char *p, unsigned char v) { p[16] = v; }

//@ 02CB0C
int func_02CB0C(void) { return *(int *)0x2DA0D8; }

//@ 02CFF0
int func_02CFF0(int **p) { return (*p)[1]; }

//@ 02E854
int func_02E854(void) { return *(int *)0x2DA464; }

//@ 036168
unsigned char func_036168(unsigned char **p) { return (*p)[12]; }

//@ 036174
unsigned char func_036174(unsigned char **p) { return (*p)[13]; }

//@ 0361C8
int func_0361C8(int **p) { return (*p)[19]; }

//@ 0361D4
int func_0361D4(int **p) { return (*p)[29]; }

//@ 0361E0
unsigned char func_0361E0(unsigned char **p) { return (*p)[524]; }

//@ 036780
unsigned char func_036780(unsigned char **p) { return (*p)[12]; }

//@ 03678C
int func_03678C(int **p) { return (*p)[11]; }

//@ 036CC8
unsigned char func_036CC8(unsigned char **p) { return (*p)[12]; }

//@ 036CD4
int func_036CD4(int **p) { return (*p)[12]; }

//@ 037210
unsigned char func_037210(unsigned char **p) { return (*p)[12]; }

//@ 03721C
int func_03721C(int **p) { return (*p)[14]; }

//@ 037B50
unsigned char func_037B50(unsigned char **p) { return (*p)[12]; }

//@ 037B5C
int func_037B5C(int **p) { return (*p)[11]; }

//@ 037F30
unsigned char func_037F30(unsigned char **p) { return (*p)[12]; }

//@ 06EC74
void func_06EC74(char *p, unsigned char v) { p[16496] = v; }

//@ 06FCB0
void func_06FCB0(char *p, unsigned char v) { p[27476] = v; }

//@ 0710EC
void func_0710EC(char *p, unsigned char v) { p[16500] = v; }

//@ 080F58
void func_080F58(int *p, int a, int b) { p[6] = a; p[7] = b; }

//@ 0844F0
void func_0844F0(char *p, unsigned char v) { p[1104] = v; }

//@ 086958
int func_086958(int *p) { return *p +112; }

//@ 089AE8
int func_089AE8(int **p) { return (*p)[415]; }

//@ 08AFE8
void func_08AFE8(char *p, unsigned char v) { p[1589] = v; }

//@ 08B5CC
void func_08B5CC(char *p, unsigned char v) { p[1585] = v; }

//@ 0935B8
void func_0935B8(char *p, unsigned char v) { p[168] = v; }

//@ 0943D8
void func_0943D8(char *p, unsigned char v) { p[189] = v; }

//@ 0CD06C
int func_0CD06C(void) { return *(int *)0x2E46E4; }

//@ 0CD094
int func_0CD094(void) { return *(int *)0x2E46E8; }

//@ 0DBB88
void func_0DBB88(char *p, unsigned char v) { p[29016] = v; }

//@ 0DEC90
int func_0DEC90(int *p) { return *p +1052; }

//@ 0DEC9C
int func_0DEC9C(int *p) { return *p +3156; }

//@ 0DECA8
int func_0DECA8(int *p) { return *p +5948; }

//@ 0DEEF4
int func_0DEEF4(int *p) { return *p +3132; }

//@ 0DEF0C
int func_0DEF0C(int **p) { return (*p)[2127]; }

//@ 0DF214
int func_0DF214(int *p) { return *p +8520; }

//@ 0DF220
int func_0DF220(int **p) { return (*p)[4]; }

//@ 0DF4E0
int func_0DF4E0(int **p) { return (*p)[2492]; }

//@ 0DF554
int func_0DF554(int **p) { return (*p)[2493]; }

//@ 0DF560
int func_0DF560(int *p) { return *p +9976; }

//@ 0DF56C
int func_0DF56C(int *p) { return *p +9982; }

//@ 0DFCF8
unsigned char func_0DFCF8(unsigned char **p) { return (*p)[0]; }

//@ 0DFF3C
unsigned char func_0DFF3C(unsigned char **p) { return (*p)[1]; }

//@ 0E1B68
unsigned char func_0E1B68(unsigned char **p) { return (*p)[0]; }

//@ 0E1B74
unsigned char func_0E1B74(unsigned char **p) { return (*p)[1]; }

//@ 0E1B80
unsigned char func_0E1B80(unsigned char **p) { return (*p)[3]; }

//@ 0E1B8C
unsigned char func_0E1B8C(unsigned char **p) { return (*p)[4]; }

//@ 0E1B98
unsigned char func_0E1B98(unsigned char **p) { return (*p)[5]; }

//@ 0E1BA4
unsigned char func_0E1BA4(unsigned char **p) { return (*p)[6]; }

//@ 0E1BB0
unsigned char func_0E1BB0(unsigned char **p) { return (*p)[13]; }

//@ 0E1BBC
unsigned char func_0E1BBC(unsigned char **p) { return (*p)[14]; }

//@ 0E1BC8
unsigned char func_0E1BC8(unsigned char **p) { return (*p)[15]; }

//@ 0E1BD4
unsigned char func_0E1BD4(unsigned char **p) { return (*p)[16]; }

//@ 0E1BE0
unsigned char func_0E1BE0(unsigned char **p) { return (*p)[7]; }

//@ 0E1BEC
unsigned char func_0E1BEC(unsigned char **p) { return (*p)[8]; }

//@ 0E1BF8
unsigned char func_0E1BF8(unsigned char **p) { return (*p)[9]; }

//@ 0E1C04
unsigned char func_0E1C04(unsigned char **p) { return (*p)[10]; }

//@ 0E1C10
unsigned char func_0E1C10(unsigned char **p) { return (*p)[11]; }

//@ 0E1C1C
unsigned char func_0E1C1C(unsigned char **p) { return (*p)[12]; }

//@ 0E1CA8
int func_0E1CA8(int *p) { return *p +12; }

//@ 0E1CB4
int func_0E1CB4(int *p) { return *p +16; }

//@ 0E2400
int func_0E2400(void) { return *(int *)0x2E4E50; }

//@ 0E459C
int func_0E459C(int **p) { return (*p)[1]; }

//@ 0E7958
int func_0E7958(void) { return *(int *)0x01F5E8; }

//@ 0E79A0
void func_0E79A0(char *p, unsigned char v) { p[0] = v; }

//@ 0E8100
int func_0E8100(int **p) { return (*p)[0]; }

//@ 0E8EA4
int func_0E8EA4(void) { return *(int *)0x2E51A0; }

//@ 0EB8C8
unsigned char func_0EB8C8(unsigned char **p) { return (*p)[1572]; }

//@ 0EBF70
unsigned char func_0EBF70(unsigned char **p) { return (*p)[1564]; }

//@ 0EBF7C
int func_0EBF7C(int **p) { return (*p)[9]; }

//@ 0EC100
void func_0EC100(int unused, int v) { *(int *)0x2E5200 = v; }

//@ 0ED820
int func_0ED820(int *p) { return *p +32; }

//@ 0ED880
int func_0ED880(int **p) { return (*p)[990]; }

//@ 0ED8E8
unsigned char func_0ED8E8(unsigned char **p) { return (*p)[0]; }

//@ 0EF69C
void func_0EF69C(char *p, unsigned char v) { p[71] = v; }

//@ 0EF6A8
void func_0EF6A8(char *p, unsigned char v) { p[72] = v; }

//@ 0EF6DC
void func_0EF6DC(char *p, unsigned char v) { p[76] = v; }

//@ 0F0F80
void func_0F0F80(char *p, unsigned char v) { p[80] = v; }

//@ 0F2FDC
void func_0F2FDC(char *p, unsigned char v) { p[60] = v; }

//@ 0F367C
void func_0F367C(int *p, int a, int b) { p[44] = a; p[45] = b; }

//@ 0F3AA8
void func_0F3AA8(char *p, unsigned char v) { p[184] = v; }

//@ 0F5064
void func_0F5064(int *p, int a, int b) { p[28] = a; p[29] = b; }

//@ 0F5070
void func_0F5070(char *p, unsigned char v) { p[120] = v; }

//@ 0F5134
void func_0F5134(char *p, unsigned char v) { p[121] = v; }

//@ 0F9F5C
void func_0F9F5C(int *p, int a, int b) { p[28] = a; p[29] = b; }

//@ 0F9F68
void func_0F9F68(char *p, unsigned char v) { p[120] = v; }

//@ 10B224
void func_10B224(int unused) { *(int *)0x2E8DE4 = 0; }

//@ 10B230
int func_10B230(void) { return *(int *)0x2E8DE4; }

//@ 10D000
int func_10D000(void) { return *(int *)0x2E8EB0; }

//@ 10EA2C
int func_10EA2C(void) { return *(int *)0x2E8ED0; }

//@ 129AA4
int func_129AA4(void) { return *(int *)0x2E90F8; }

//@ 13A584
int func_0013A584(void) { return jtbl_0000F67C; }

//@ 15F7C0
int func_15F7C0(void) { return *(int *)0x2E8574; }
