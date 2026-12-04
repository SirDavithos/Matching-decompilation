/* Frame-and-call wrappers: save $ra, call one function, restore and
 * return (optionally returning a constant).  One line per function.
 * Verified at -O2; `//@` names the address for tools/batch.py.
 */

//@ 008728
void func_008728(){ func_009BCC(); }

//@ 00ED00
void func_00ED00(char *p){ func_0F5198(p + 44); }

//@ 0103F4
void func_0103F4(int *p){ func_00E950(p[8]); }

//@ 019F34
void func_019F34(){ func_01AA10(); }

//@ 01B310
void func_01B310(){ func_0F5064(); }

//@ 01B32C
void func_01B32C(){ func_0F505C(); }

//@ 01B3B8
void func_01B3B8(){ func_0F5054(); }

//@ 01FC8C
void func_01FC8C(){ func_0F5054(); }

//@ 023D2C
void func_023D2C(){ func_025568(); }

//@ 023D48
void func_023D48(){ func_025664(); }

//@ 023D64
void func_023D64(){ func_025700(); }

//@ 023D80
void func_023D80(char *p){ func_026680(p + 12); }

//@ 023D9C
void func_023D9C(char *p){ func_025ED8(p + 12); }

//@ 023DB8
void func_023DB8(char *p){ func_026004(p + 12); }

//@ 023DD4
void func_023DD4(char *p){ func_026114(p + 12); }

//@ 023DF0
void func_023DF0(char *p){ func_026224(p + 12); }

//@ 023E0C
void func_023E0C(char *p){ func_026334(p + 12); }

//@ 023E28
void func_023E28(char *p){ func_026444(p + 12); }

//@ 023E44
void func_023E44(char *p){ func_026554(p + 12); }

//@ 023E60
void func_023E60(char *p){ func_026FD4(p + 44); }

//@ 023EC4
void func_023EC4(char *p){ func_027A18(p + 68); }

//@ 023EE0
void func_023EE0(char *p){ func_027B50(p + 68); }

//@ 026664
void func_026664(int *p){ func_0F5164(p[0]); }

//@ 02C5CC
void func_02C5CC(char *p){ func_02BB80(p + 48); }

//@ 02CDC8
void func_02CDC8(int *p){ func_1772D4(p[0]); }

//@ 032BE0
void func_032BE0(){ func_02D030(); }

//@ 03612C
void func_03612C(int *p){ func_1B045C(p[0]); }

//@ 036534
void func_036534(int *p){ func_1B2E0C(p[0]); }

//@ 036A7C
void func_036A7C(int *p){ func_1B3B90(p[0]); }

//@ 036FC4
void func_036FC4(int *p){ func_1B47E0(p[0]); }

//@ 0375F0
void func_0375F0(int *p){ func_1B54C8(p[0]); }

//@ 037A54
void func_037A54(int *p){ func_1B6A80(p[0]); }

//@ 037E40
void func_037E40(int *p){ func_1B7644(p[0]); }

//@ 0380F4
void func_0380F4(int *p){ func_1B7D68(p[0]); }

//@ 04666C
void func_04666C(char *p){ func_0EA26C(p + 20); }

//@ 047D78
void func_047D78(char *p){ func_0EA26C(p + 24); }

//@ 04B940
void func_04B940(int *p){ func_089130(p[0]); }

//@ 04C564
void func_04C564(char *p){ func_0EA248(p + 8); }

//@ 04C580
void func_04C580(char *p){ func_0EA26C(p + 8); }

//@ 053B54
void func_053B54(int *p){ func_0460E0(p[0]); }

//@ 072B3C
void func_072B3C(char *p){ func_0726B8(p + 32); }

//@ 072DB0
void func_072DB0(char *p){ func_072608(p + 32); }

//@ 073A9C
void func_073A9C(char *p){ func_073760(p + 32); }

//@ 073CF8
void func_073CF8(char *p){ func_0736BC(p + 32); }

//@ 077E04
void func_077E04(){ func_078064(); }

//@ 07C13C
void func_07C13C(){ func_0E9690(); }

//@ 0846B0
void func_0846B0(char *p){ func_115F58(p + 16); }

//@ 086164
void func_086164(int *p){ func_1C67D4(p[0]); }

//@ 086DEC
void func_086DEC(int *p){ func_1C7038(p[0]); }

//@ 087F9C
void func_087F9C(int *p){ func_1C898C(p[0]); }

//@ 087FB8
void func_087FB8(int *p){ func_1C953C(p[0]); }

//@ 08957C
void func_08957C(){ func_0E94DC(); }

//@ 08A638
void func_08A638(int *p){ func_1CBF5C(p[0]); }

//@ 0C32B4
void func_0C32B4(){ func_06D5B4(); }

//@ 0D58C4
void func_0D58C4(){ func_0D7BDC(); }

//@ 0DB2CC
int func_0DB2CC(){ func_07AE50(); return 506; }

//@ 0DBBAC
void func_0DBBAC(char *p){ func_0DB460(p + 25356); }

//@ 0E1D34
void func_0E1D34(int *p){ func_1EAC80(p[0]); }

//@ 0E316C
void func_0E316C(){ func_115F58(); }

//@ 0E32C8
void func_0E32C8(){ func_0E6A2C(); }

//@ 0E412C
void func_0E412C(int *p){ func_1F2C14(p[0]); }

//@ 0E4434
void func_0E4434(int *p){ func_1F2ED0(p[0]); }

//@ 0E46E4
void func_0E46E4(int *p){ func_1F34D0(p[0]); }

//@ 0E4ECC
void func_0E4ECC(){ func_129C28(); }

//@ 0E5BB8
void func_0E5BB8(){ func_129BF0(); }

//@ 0E5BD4
void func_0E5BD4(){ func_129C0C(); }

//@ 0E5C14
void func_0E5C14(){ func_0E5D34(); }

//@ 0E5C54
void func_0E5C54(){ func_0E5D34(); }

//@ 0E61F4
void func_0E61F4(){ func_156B48(); }

//@ 0E81CC
void func_0E81CC(){ func_142A88(); }

//@ 0EB154
void func_0EB154(int *p){ func_1F4C3C(p[0]); }

//@ 0EB5D0
void func_0EB5D0(int *p){ func_1F5004(p[0]); }

//@ 0EB5EC
void func_0EB5EC(int *p){ func_1F53E8(p[0]); }

//@ 0ECD3C
void func_0ECD3C(){ func_0ECB78(); }

//@ 0EE64C
void func_0EE64C(int *p){ func_1F5CC0(p[0]); }

//@ 10C3C8
void func_10C3C8(){ func_10C330(); }

//@ 1166B8
void func_1166B8(int *p){ func_115F58(p[3]); }

//@ 11BC0C
void func_11BC0C(){ func_11BB7C(); }

//@ 11FEC8
void func_11FEC8(char *p){ func_164698(p + 36); }

//@ 1228FC
void func_1228FC(){ func_122638(); }

//@ 1264D4
void func_1264D4(int *p){ func_127840(p[7]); }

//@ 1264F0
void func_1264F0(int *p){ func_127848(p[7]); }

//@ 128214
void func_128214(){ func_128EE0(); }

//@ 1287AC
void func_1287AC(){ func_13C27C(); }

//@ 1287C8
void func_1287C8(){ func_13C284(); }

//@ 129AB0
void func_129AB0(){ func_1387F8(); }

//@ 129BF0
void func_129BF0(){ func_138204(); }

//@ 129C0C
void func_129C0C(){ func_13825C(); }

//@ 129C28
void func_129C28(){ func_138AF4(); }

//@ 129E40
void func_129E40(){ func_131094(); }

//@ 129E5C
void func_129E5C(){ func_1310F0(); }

//@ 129E80
void func_129E80(){ func_131128(); }

//@ 129E9C
void func_129E9C(){ func_131168(); }

//@ 129EB8
void func_129EB8(){ func_131200(); }

//@ 129ED4
void func_129ED4(){ func_13121C(); }

//@ 129EF0
void func_129EF0(){ func_131294(); }

//@ 129F14
void func_129F14(){ func_1312B0(); }

//@ 129F30
void func_129F30(){ func_1313E8(); }

//@ 129F4C
void func_129F4C(){ func_1313F0(); }

//@ 129F68
void func_129F68(){ func_13140C(); }

//@ 129F84
void func_129F84(){ func_131490(); }

//@ 129FA0
void func_129FA0(){ func_1314C8(); }

//@ 12A918
void func_12A918(int *p){ func_13A7BC(p[1]); }

//@ 12A934
void func_12A934(int *p){ func_13A7C4(p[1]); }

//@ 12AAA4
void func_12AAA4(int *p){ func_1394E0(p[1]); }

//@ 12AE14
void func_12AE14(int *p){ func_13A718(p[1]); }

//@ 12AE30
void func_12AE30(int *p){ func_13A720(p[1]); }

//@ 12AE4C
void func_12AE4C(int *p){ func_13A728(p[1]); }

//@ 12AE68
void func_12AE68(int *p){ func_13A768(p[1]); }

//@ 12AE84
void func_12AE84(int *p){ func_13A7CC(p[1]); }

//@ 12AEA0
void func_12AEA0(int *p){ func_13A7D4(p[1]); }

//@ 12AEE0
void func_12AEE0(int *p){ func_13A7F0(p[1]); }

//@ 12AEFC
void func_12AEFC(int *p){ func_13A7F8(p[1]); }

//@ 12AFE0
void func_12AFE0(int *p){ func_13A820(p[1]); }

//@ 12AFFC
void func_12AFFC(int *p){ func_13A868(p[1]); }

//@ 12BAE0
void func_12BAE0(){ func_13C244(); }

//@ 12BAFC
void func_12BAFC(){ func_13C260(); }

//@ 12BB18
void func_12BB18(){ func_13C27C(); }

//@ 12BB34
void func_12BB34(){ func_13C284(); }

//@ 130960
void func_130960(){ func_138204(); }

//@ 13097C
void func_13097C(){ func_13825C(); }

//@ 131294
void func_131294(int *p){ func_13479C(p[4]); }

//@ 1313F0
void func_1313F0(int *p){ func_133E68(p[4]); }

//@ 132F34
void func_132F34(){ func_131D24(); }

//@ 1349D8
void func_1349D8(){ func_138204(); }

//@ 1349F4
void func_1349F4(){ func_13825C(); }

//@ 13776C
void func_13776C(){ func_137B44(); }

//@ 13C244
void func_13C244(){ func_138204(); }

//@ 13C260
void func_13C260(){ func_13825C(); }

//@ 140574
void func_140574(){ func_138204(); }

//@ 140590
void func_140590(){ func_13825C(); }

//@ 1405AC
void func_1405AC(){ func_1383C4(); }

//@ 145110
void func_145110(){ func_14512C(); }

//@ 14B098
void func_14B098(char *p){ func_155690(p + 40); }

//@ 14C5EC
void func_14C5EC(){ func_14C7B4(); }

//@ 14C900
void func_14C900(){ func_15FC5C(); }

//@ 14CA78
void func_14CA78(int *p){ func_14F8B0(p[21]); }

//@ 14FD50
void func_14FD50(){ func_14FD88(); }

//@ 14FD6C
void func_14FD6C(){ func_14FDA4(); }

//@ 1510C8
void func_1510C8(char *p){ func_15FA90(p + 156); }

//@ 1525C0
void func_1525C0(){ func_14C7B4(); }

//@ 152B14
void func_152B14(){ func_1528A4(); }

//@ 154B38
void func_154B38(){ func_1547D8(); }

//@ 156B24
void func_156B24(){ func_138170(); }

//@ 1576CC
void func_1576CC(){ func_12BC54(); }

//@ 15776C
void func_15776C(){ func_12C2C8(); }

//@ 1577E0
void func_1577E0(){ func_12C1F8(); }

//@ 157B10
void func_157B10(){ func_1579E4(); }

//@ 161154
void func_161154(){ func_161040(); }

//@ 164EEC
void func_164EEC(){ func_1666F4(); }

//@ 1DC014
void func_1DC014(){ func_0CF424(); }

//@ 090B84
void func_090B84(int x){ func_1164CC(x, x); }
