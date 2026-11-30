/* Two-instruction accessors: a single load or store and a return.
 *
 * Auto-detected from the pattern `<load|store> r, off(a0); jr $ra` (in either
 * order) and verified byte for byte at -O2.  The `//@` marker names the
 * address so tools/batch.py can compile each function on its own.
 *
 * Two candidates are excluded: func_00094454 (short store at 74) and
 * func_001313E8 (char store at 45), whose codegen does not come from this
 * shape.
 */

//@ 004DB4
void func_004DB4(int *p, int v) { p[2] = v; }

//@ 004DBC
void func_004DBC(int *p, int v) { p[3] = v; }

//@ 004DC4
void func_004DC4(int *p, int v) { p[4] = v; }

//@ 00BB78
void func_00BB78(int *p, int v) { p[5] = v; }

//@ 019F08
void func_019F08(int *p, int v) { p[0] = v; }

//@ 01AAA0
void func_01AAA0(int *p, int v) { p[1] = v; }

//@ 01C154
void func_01C154(int *p, int v) { p[0] = v; }

//@ 01FF94
int func_01FF94(int *p) { return p[0]; }

//@ 01FF9C
int func_01FF9C(int *p) { return p[1]; }

//@ 01FFA4
int func_01FFA4(int *p) { return p[2]; }

//@ 02C174
int func_02C174(int *p) { return p[2]; }

//@ 043E6C
int func_043E6C(int *p) { return p[0]; }

//@ 0464C8
int func_0464C8(int *p) { return p[7]; }

//@ 047AD4
int func_047AD4(int *p) { return p[8]; }

//@ 04C55C
int func_04C55C(int *p) { return p[4]; }

//@ 06EC64
void func_06EC64(int *p, int v) { p[4122] = v; }

//@ 06EC6C
void func_06EC6C(int *p, int v) { p[4123] = v; }

//@ 06FABC
int func_06FABC(int *p) { return p[6867]; }

//@ 06FBBC
unsigned char func_06FBBC(unsigned char *p) { return p[27476]; }

//@ 0710DC
void func_0710DC(int *p, int v) { p[4123] = v; }

//@ 0710E4
void func_0710E4(int *p, int v) { p[4124] = v; }

//@ 084614
void func_084614(int *p, int v) { p[137] = v; }

//@ 084698
void func_084698(int *p, int v) { p[275] = v; }

//@ 0846A0
unsigned char func_0846A0(unsigned char *p) { return p[1116]; }

//@ 08AFE0
unsigned char func_08AFE0(unsigned char *p) { return p[1589]; }

//@ 08B544
signed char func_08B544(signed char *p) { return p[1584]; }

//@ 08B5C4
unsigned char func_08B5C4(unsigned char *p) { return p[1585]; }

//@ 092AAC
unsigned char func_092AAC(unsigned char *p) { return p[76]; }

//@ 0930D0
signed char func_0930D0(signed char *p) { return p[88]; }

//@ 0930D8
signed char func_0930D8(signed char *p) { return p[89]; }

//@ 093AA0
signed char func_093AA0(signed char *p) { return p[101]; }

//@ 0968D4
unsigned char func_0968D4(unsigned char *p) { return p[93]; }

//@ 096968
signed char func_096968(signed char *p) { return p[80]; }

//@ 0A2CF4
signed char func_0A2CF4(signed char *p) { return p[13]; }

//@ 0A31B8
unsigned char func_0A31B8(unsigned char *p) { return p[21]; }

//@ 0A31C0
unsigned char func_0A31C0(unsigned char *p) { return p[22]; }

//@ 0A31C8
unsigned char func_0A31C8(unsigned char *p) { return p[23]; }

//@ 0A31D0
unsigned char func_0A31D0(unsigned char *p) { return p[24]; }

//@ 0AAB0C
unsigned char func_0AAB0C(unsigned char *p) { return p[15]; }

//@ 0CF4B8
void func_0CF4B8(int *p, int v) { p[2] = v; }

//@ 0D360C
int func_0D360C(int *p) { return p[0]; }

//@ 0D368C
int func_0D368C(int *p) { return p[1]; }

//@ 0DB6E8
int func_0DB6E8(int *p) { return p[0]; }

//@ 0DBB70
int func_0DBB70(int *p) { return p[7251]; }

//@ 0DBB78
unsigned char func_0DBB78(unsigned char *p) { return p[29001]; }

//@ 0DBB80
unsigned char func_0DBB80(unsigned char *p) { return p[29009]; }

//@ 0DBB94
unsigned char func_0DBB94(unsigned char *p) { return p[29016]; }

//@ 0DBB9C
int func_0DBB9C(int *p) { return p[7256]; }

//@ 0DBBA4
int func_0DBBA4(int *p) { return p[7257]; }

//@ 0E19E8
unsigned char func_0E19E8(unsigned char *p) { return p[8372]; }

//@ 0EF6B4
void func_0EF6B4(int *p, int v) { p[21] = v; }

//@ 0EF6F0
unsigned char func_0EF6F0(unsigned char *p) { return p[75]; }

//@ 0F12D0
unsigned char func_0F12D0(unsigned char *p) { return p[104]; }

//@ 0F1944
int func_0F1944(int *p) { return p[1]; }

//@ 0F2D74
int func_0F2D74(int *p) { return p[13]; }

//@ 0F3688
int func_0F3688(int *p) { return p[44]; }

//@ 0F37D4
void func_0F37D4(int *p, int v) { p[16] = v; }

//@ 0F3FEC
int func_0F3FEC(int *p) { return p[11]; }

//@ 0F5054
void func_0F5054(int *p, int v) { p[11] = v; }

//@ 0F5164
int func_0F5164(int *p) { return p[23]; }

//@ 0F9F48
void func_0F9F48(int *p, int v) { p[11] = v; }

//@ 0F9F74
int func_0F9F74(int *p) { return p[45]; }

//@ 0FAE88
unsigned short func_0FAE88(unsigned short *p) { return p[2742]; }

//@ 0FAEA4
unsigned char func_0FAEA4(unsigned char *p) { return p[164]; }

//@ 0FAEAC
int func_0FAEAC(int *p) { return p[33]; }

//@ 1166B0
int func_1166B0(int *p) { return p[3]; }

//@ 1263BC
int func_1263BC(int *p) { return p[4]; }

//@ 127840
void func_127840(int *p, int v) { p[15] = v; }

//@ 127848
void func_127848(int *p, int v) { p[16] = v; }

//@ 127BB4
void func_127BB4(int *p, int v) { p[11] = v; }

//@ 127BBC
int func_127BBC(int *p) { return p[9]; }

//@ 127BC4
int func_127BC4(int *p) { return p[10]; }

//@ 12A950
int func_12A950(int *p) { return p[44]; }

//@ 12AA5C
signed char func_12AA5C(signed char *p) { return p[1]; }

//@ 12ADB8
int func_12ADB8(int *p) { return p[12]; }

//@ 12ADC0
int func_12ADC0(int *p) { return p[11]; }

//@ 12ADC8
void func_12ADC8(int *p, int v) { p[13] = v; }

//@ 12ADFC
void func_12ADFC(int *p, int v) { p[15] = v; }

//@ 12AE04
void func_12AE04(int *p, int v) { p[16] = v; }

//@ 12AE0C
void func_12AE0C(int *p, int v) { p[17] = v; }

//@ 12C8A4
signed char func_12C8A4(signed char *p) { return p[77]; }

//@ 1393F8
void func_1393F8(int *p, int v) { p[8] = v; }

//@ 13A718
short func_13A718(short *p) { return p[76]; }

//@ 13A720
int func_13A720(int *p) { return p[5]; }

//@ 13A760
signed char func_13A760(signed char *p) { return p[13]; }

//@ 13A7BC
int func_13A7BC(int *p) { return p[4]; }

//@ 13A7C4
int func_13A7C4(int *p) { return p[6]; }

//@ 13A7CC
short func_13A7CC(short *p) { return p[18]; }

//@ 13A7D4
int func_13A7D4(int *p) { return p[10]; }

//@ 13A7F0
int func_13A7F0(int *p) { return p[12]; }

//@ 13A7F8
int func_13A7F8(int *p) { return p[13]; }

//@ 13A800
int func_13A800(int *p) { return p[49]; }

//@ 13A808
short func_13A808(short *p) { return p[108]; }

//@ 13A8C4
int func_13A8C4(int *p) { return p[1]; }

//@ 13A9D4
int func_13A9D4(int *p) { return p[37]; }

//@ 13A9DC
int func_13A9DC(int *p) { return p[36]; }

//@ 13D4B0
int func_13D4B0(int *p) { return p[3]; }

//@ 13D55C
int func_13D55C(int *p) { return p[4]; }

//@ 14B5B8
int func_14B5B8(int *p) { return p[0]; }

//@ 14BD48
int func_14BD48(int *p) { return p[86]; }

//@ 14EDF8
void func_14EDF8(int *p, int v) { p[3] = v; }

//@ 151760
int func_151760(int *p) { return p[3]; }

//@ 151790
int func_151790(int *p) { return p[4]; }

//@ 151798
int func_151798(int *p) { return p[18]; }

//@ 1517A0
int func_1517A0(int *p) { return p[1]; }

//@ 155300
void func_155300(int *p, int v) { p[19] = v; }

//@ 155690
int func_155690(int *p) { return p[34]; }

//@ 1556C8
unsigned short func_1556C8(unsigned short *p) { return p[54]; }

//@ 155748
unsigned short func_155748(unsigned short *p) { return p[55]; }

//@ 155750
unsigned short func_155750(unsigned short *p) { return p[56]; }

//@ 156D18
void func_156D18(int *p, int v) { p[11] = v; }

//@ 156D20
int func_156D20(int *p) { return p[11]; }

//@ 15756C
int func_15756C(int *p) { return p[10]; }

//@ 1575B8
void func_1575B8(int *p, int v) { p[20] = v; }

//@ 160CE0
int func_160CE0(int *p) { return p[12]; }

//@ 1C2CFC
void func_1C2CFC(int *p, int v) { p[11] = v; }

//@ 1C2D04
int func_1C2D04(int *p) { return p[12]; }

//@ 1CC8E0
int func_1CC8E0(int *p) { return p[0]; }

//@ 1CC8E8
int func_1CC8E8(int *p) { return p[1]; }
