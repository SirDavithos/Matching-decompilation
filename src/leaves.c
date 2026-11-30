/* Two-instruction leaves: empty bodies, constant returns, identity and
 * float field access.  Auto-detected from the binary and verified at -O2.
 * `//@` names the address for tools/batch.py.
 *
 * Nine functions return `addu $v0,$zero,$zero` (not `or`); pspsnc emits `or`
 * for every C spelling of `return 0` tried, so they are left out here.
 */

//@ 00128C
int func_00128C(void) { return 0x40; }

//@ 0062AC
void func_0062AC(void) { }

//@ 006AB0
void func_006AB0(void) { }

//@ 006ED4
void func_006ED4(void) { }

//@ 006F04
void func_006F04(void) { }

//@ 0095D8
void func_0095D8(void) { }

//@ 00A804
void func_00A804(void) { }

//@ 0105B8
void func_0105B8(void) { }

//@ 0105C0
void func_0105C0(void) { }

//@ 01070C
void func_01070C(void) { }

//@ 011A28
void func_011A28(void) { }

//@ 01255C
int func_01255C(void) { return 0x1; }

//@ 01289C
void func_01289C(void) { }

//@ 013FA0
int func_013FA0(void) { return 0x44; }

//@ 013FA8
int func_013FA8(void) { return 0x34; }

//@ 013FB0
int func_013FB0(void) { return 0x14; }

//@ 014160
int func_014160(void) { return 0xA5; }

//@ 014168
int func_014168(void) { return 0xC; }

//@ 014170
int func_014170(void) { return 0x15; }

//@ 014A58
int func_014A58(void) { return 0x49; }

//@ 014D28
int func_014D28(void) { return 0x9A; }

//@ 014FF8
int func_014FF8(void) { return 0x8; }

//@ 0152C8
int func_0152C8(void) { return 0x10A; }

//@ 016EE4
void func_016EE4(void) { }

//@ 019EF8
int func_019EF8(int a) { return a +48; }

//@ 019F00
int func_019F00(int a) { return a +64; }

//@ 01B2D8
void func_01B2D8(void) { }

//@ 01E304
void func_01E304(void) { }

//@ 01F718
void func_01F718(void) { }

//@ 01FCA8
void *func_01FCA8(void *p) { return p; }

//@ 025560
void func_025560(void) { }

//@ 025E7C
void func_025E7C(void) { }

//@ 026BD0
void func_026BD0(void) { }

//@ 026FA4
void func_026FA4(void) { }

//@ 027518
void func_027518(void) { }

//@ 02797C
void func_02797C(void) { }

//@ 0294F0
void func_0294F0(void) { }

//@ 02CE04
int func_02CE04(void) { return 0x1; }

//@ 038A74
void func_038A74(void) { }

//@ 03FB54
void func_03FB54(void) { }

//@ 041848
void func_041848(void) { }

//@ 04AB58
void func_04AB58(void) { }

//@ 04E540
void func_04E540(void) { }

//@ 05051C
void func_05051C(void) { }

//@ 051338
void func_051338(void) { }

//@ 053520
void func_053520(void) { }

//@ 056190
void func_056190(void) { }

//@ 0605F0
void func_0605F0(void) { }

//@ 062B4C
void func_062B4C(void) { }

//@ 0687D0
void func_0687D0(void) { }

//@ 06BA40
void func_06BA40(void) { }

//@ 06E288
void func_06E288(void) { }

//@ 06E290
void func_06E290(void) { }

//@ 06F23C
int func_06F23C(void) { return 0x102; }

//@ 06F244
void func_06F244(void) { }

//@ 070420
int func_070420(void) { return 0xDC; }

//@ 0712BC
void func_0712BC(void) { }

//@ 0762C0
void func_0762C0(void) { }

//@ 0776D4
void func_0776D4(void) { }

//@ 078064
void func_078064(void) { }

//@ 078BF0
void func_078BF0(void) { }

//@ 0846A8
int func_0846A8(int a) { return a +16; }

//@ 0863D4
void func_0863D4(void) { }

//@ 09053C
void *func_09053C(void *p) { return p; }

//@ 091758
float func_091758(float *p) { return p[2]; }

//@ 091760
float func_091760(float *p) { return p[3]; }

//@ 091768
float func_091768(float *p) { return p[6]; }

//@ 091770
float func_091770(float *p) { return p[7]; }

//@ 0918B8
int func_0918B8(int a) { return a +8; }

//@ 094188
int func_094188(int a) { return a +132; }

//@ 094190
int func_094190(int a) { return a +144; }

//@ 094434
float func_094434(float *p) { return p[26]; }

//@ 09443C
float func_09443C(float *p) { return p[27]; }

//@ 094444
float func_094444(float *p) { return p[30]; }

//@ 09444C
float func_09444C(float *p) { return p[31]; }

//@ 0946AC
void *func_0946AC(void *p) { return p; }

//@ 0A2C5C
void *func_0A2C5C(void *p) { return p; }

//@ 0AB9F0
int func_0AB9F0(int a) { return a +48; }

//@ 0C2754
void func_0C2754(void) { }

//@ 0C30DC
void func_0C30DC(void) { }

//@ 0C71E0
void func_0C71E0(void) { }

//@ 0D1E9C
void func_0D1E9C(void) { }

//@ 0D3020
void func_0D3020(void) { }

//@ 0DB604
void *func_0DB604(void *p) { return p; }

//@ 0DB60C
int func_0DB60C(int a) { return a +1212; }

//@ 0DFBC8
int func_0DFBC8(void) { return 0x7520; }

//@ 0E64DC
void func_0E64DC(void) { }

//@ 0E6774
int func_0E6774(void) { return 0x1; }

//@ 0E6C3C
int func_0E6C3C(void) { return 0x1E; }

//@ 0E6C44
int func_0E6C44(void) { return 0x2; }

//@ 0E6EC8
void func_0E6EC8(void) { }

//@ 0E7010
void func_0E7010(void) { }

//@ 0E7018
void func_0E7018(void) { }

//@ 0E7020
void func_0E7020(void) { }

//@ 0E7054
void func_0E7054(void) { }

//@ 0E7064
void func_0E7064(void) { }

//@ 0E7B10
float func_0E7B10(void) { return 0.0f; }

//@ 0E7B18
float func_0E7B18(void) { return 0.0f; }

//@ 0E7B20
float func_0E7B20(void) { return 0.0f; }

//@ 0E7B28
float func_0E7B28(void) { return 0.0f; }

//@ 0E7B70
void func_0E7B70(void) { }

//@ 0E7B88
void func_0E7B88(void) { }

//@ 0EA68C
void func_0EA68C(void) { }

//@ 0EA764
void func_0EA764(void) { }

//@ 0EAF20
void func_0EAF20(void) { }

//@ 0EC498
void func_0EC498(void) { }

//@ 0EDFD0
int func_0EDFD0(int a) { return a +112; }

//@ 0EE0AC
int func_0EE0AC(int a) { return a +48; }

//@ 0EEF60
void func_0EEF60(void) { }

//@ 0EF6E8
void func_0EF6E8(float *p, float v) { p[67] = v; }

//@ 0F0E14
int func_0F0E14(int a) { return a +112; }

//@ 0F505C
void func_0F505C(float *p, float v) { p[27] = v; }

//@ 0F6C78
void func_0F6C78(void) { }

//@ 0FCB50
void func_0FCB50(void) { }

//@ 0FCB58
void func_0FCB58(void) { }

//@ 0FCB60
void func_0FCB60(void) { }

//@ 0FCB68
void func_0FCB68(void) { }

//@ 10C330
void func_10C330(void) { }

//@ 1112D0
void func_1112D0(void) { }

//@ 1112D8
void func_1112D8(void) { }

//@ 11F908
int func_11F908(void) { return 0x2; }

//@ 11F910
int func_11F910(void) { return 0x1; }

//@ 11F920
int func_11F920(void) { return 0x8; }

//@ 11F928
int func_11F928(void) { return 0x9; }

//@ 11F930
int func_11F930(void) { return 0xA; }

//@ 11F938
int func_11F938(void) { return 0x108; }

//@ 11F940
int func_11F940(void) { return 0x109; }

//@ 11F948
int func_11F948(void) { return 0x10A; }

//@ 11FA58
int func_11FA58(void) { return 0x20; }

//@ 11FA60
int func_11FA60(void) { return 0x4; }

//@ 129E78
void func_129E78(void) { }

//@ 129FBC
void func_129FBC(void) { }

//@ 129FC4
void func_129FC4(void) { }

//@ 12AFD8
int func_12AFD8(int a) { return a +96; }

//@ 12C69C
void func_12C69C(void) { }

//@ 130950
void func_130950(void) { }

//@ 130958
void func_130958(void) { }

//@ 13C27C
void func_13C27C(void) { }

//@ 13C284
void func_13C284(void) { }

//@ 13D1B0
void func_13D1B0(void) { }

//@ 1434A0
void func_1434A0(void) { }

//@ 1555FC
int func_1555FC(int a) { return a +1848; }

//@ 15565C
int func_15565C(int a) { return a +1024; }

//@ 156B40
void func_156B40(void) { }

//@ 157660
void func_157660(void) { }

//@ 15FA80
void func_15FA80(void) { }

//@ 15FA88
void func_15FA88(void) { }

//@ 160390
void func_160390(void) { }

//@ 16643C
void func_16643C(void) { }

//@ 1B2E04
void func_1B2E04(void) { }

//@ 1B3B88
void func_1B3B88(void) { }

//@ 1B47D8
void func_1B47D8(void) { }

//@ 1B763C
void func_1B763C(void) { }

//@ 1BB95C
void func_1BB95C(void) { }

//@ 1BBA8C
void func_1BBA8C(void) { }

//@ 1BCFF8
void func_1BCFF8(void) { }

//@ 1BD360
void func_1BD360(void) { }

//@ 1BD3B8
void func_1BD3B8(void) { }

//@ 1BDBBC
void func_1BDBBC(void) { }

//@ 1BE074
void func_1BE074(void) { }

//@ 1BE0D8
void func_1BE0D8(void) { }

//@ 1BE0EC
void func_1BE0EC(void) { }

//@ 1BF1C8
void func_1BF1C8(void) { }

//@ 1BF4D0
void func_1BF4D0(void) { }

//@ 1C0B58
void func_1C0B58(void) { }

//@ 1C0BB8
void func_1C0BB8(void) { }

//@ 1C0BCC
void func_1C0BCC(void) { }

//@ 1C2740
int func_1C2740(void) { return 0x7D1; }

//@ 1C2748
void func_1C2748(void) { }

//@ 1C2750
void func_1C2750(void) { }

//@ 1C2758
void func_1C2758(void) { }

//@ 1C2760
void func_1C2760(void) { }

//@ 1C2CC4
void func_1C2CC4(void) { }

//@ 1C2CCC
void func_1C2CCC(void) { }

//@ 1C2CD4
void func_1C2CD4(void) { }

//@ 1C2CDC
void func_1C2CDC(void) { }

//@ 1C2CE4
void func_1C2CE4(void) { }

//@ 1C2CF4
void func_1C2CF4(void) { }

//@ 1CADE4
void func_1CADE4(void) { }

//@ 1CB2E4
void func_1CB2E4(void) { }

//@ 1EC190
void func_1EC190(void) { }

//@ 1ED68C
void func_1ED68C(void) { }

//@ 1EE32C
void func_1EE32C(void) { }

//@ 1EE37C
void func_1EE37C(void) { }

//@ 1EE640
void func_1EE640(void) { }

//@ 1EE774
void func_1EE774(void) { }

//@ 1EE7C4
void func_1EE7C4(void) { }

//@ 1EE814
void func_1EE814(void) { }

//@ 1EE864
void func_1EE864(void) { }

//@ 1EE8B4
void func_1EE8B4(void) { }

//@ 1EE904
void func_1EE904(void) { }

//@ 1EE9CC
void func_1EE9CC(void) { }

//@ 1EEABC
void func_1EEABC(void) { }

//@ 1EEAC4
void func_1EEAC4(void) { }

//@ 1EEACC
void func_1EEACC(void) { }

//@ 1F0D94
void func_1F0D94(void) { }

//@ 1F0DE4
void func_1F0DE4(void) { }

//@ 1F0E34
void func_1F0E34(void) { }

//@ 1F13E4
void func_1F13E4(void) { }

//@ 1F1434
void func_1F1434(void) { }

//@ 1F23C4
void func_1F23C4(void) { }

//@ 1F26D0
void func_1F26D0(void) { }

//@ 1F2A90
void func_1F2A90(void) { }

//@ 1F2BFC
void func_1F2BFC(void) { }

//@ 1F2C04
void func_1F2C04(void) { }

//@ 1F2C0C
void func_1F2C0C(void) { }

//@ 1F6F10
void func_1F6F10(void) { }
