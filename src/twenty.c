/* Deleting destructors (C++): `if (this)` runs the base and member
 * destructors, then `if (flag & 1)` calls the deallocator.  The body
 * statements come from the instruction stream: calls with a pointer
 * argument, a pointer plus a constant, and stores of a vtable
 * address.  All verified at -O2 with pspsnc.
 */

//@ 005430
void func_005430(int *p,int flag){ if(p){ func_004D5C(p); if(flag&1) func_0E6A08(p); } }

//@ 00A8F0
void func_00A8F0(int *p,int flag){ if(p){ func_00AE20(p); if(flag&1) func_0E6A08(p); } }

//@ 00EA30
void func_00EA30(int *p,int flag){ if(p){ func_00EC6C(p); func_0F4C48((char *)p+44, 2); if(flag&1) func_0E6A08(p); } }

//@ 0159C4
void func_0159C4(int *p,int flag){ if(p){ func_0160E8(p); if(flag&1) func_0E6A08(p); } }

//@ 01914C
void func_01914C(int *p,int flag){ if(p){ func_019774(p); if(flag&1) func_0E6A08(p); } }

//@ 01C0C0
void func_01C0C0(int *p,int flag){ if(p){ func_01C15C(p); func_0F4C48((char *)p+1372, 2); func_0F4C48((char *)p+1244, 2); func_0F4C48((char *)p+1116, 2); func_0F4C48((char *)p+988, 2); func_01F380((char *)p+700, 2); func_01B550((char *)p+36, 2); if(flag&1) func_0E6A08(p); } }

//@ 01F380
void func_01F380(int *p,int flag){ if(p){ func_01F6B4(p); func_0F4C48((char *)p+144, 2); func_01F9C4(p, 2); if(flag&1) func_0E6A08(p); } }

//@ 01F9C4
void func_01F9C4(int *p,int flag){ if(p){ func_01FBEC(p); func_0F4C48(p, 2); if(flag&1) func_0E6A08(p); } }

//@ 023B00
void func_023B00(int *p,int flag){ if(p){ func_027680((char *)p+68, 2); func_0271FC((char *)p+56, 2); func_026CF8((char *)p+44, 2); func_026958((char *)p+28, 2); func_025B50((char *)p+12, 2); func_0252EC(p, 2); if(flag&1) func_0E6A08(p); } }

//@ 072D30
void func_072D30(int *p,int flag){ if(p){ *(int *)((char *)p+16) = 0x2EB03C; *(int *)((char *)p+28) = 0x2EB084; func_072114((char *)p+32, 2); func_0EEE64((char *)p+20, 0); func_0E6FDC(p, 0); if(flag&1) func_0E7064(p); } }

//@ 073C78
void func_073C78(int *p,int flag){ if(p){ *(int *)((char *)p+16) = 0x2EB09C; *(int *)((char *)p+28) = 0x2EB0E4; func_0732DC((char *)p+32, 2); func_0EEE64((char *)p+20, 0); func_0E6FDC(p, 0); if(flag&1) func_0E7064(p); } }

//@ 076438
void func_076438(int *p,int flag){ if(p){ *(int *)((char *)p+16) = 0x2EB15C; *(int *)((char *)p+28) = 0x2EB1A4; func_0EEE64((char *)p+20, 0); func_0E6FDC(p, 0); if(flag&1) func_0E7064(p); } }

//@ 07EA70
void func_07EA70(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EB344; func_07D86C(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 07EBC4
void func_07EBC4(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EB36C; func_07EA70(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 07EC60
void func_07EC60(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EB394; func_07EA70(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 07ECF8
void func_07ECF8(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EB3BC; func_07D86C(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 0A1BB8
void func_0A1BB8(int *p,int flag){ if(p){ func_0A1C9C(p); if(flag&1) func_0E6A08(p); } }

//@ 0B36BC
void func_0B36BC(int *p,int flag){ if(p){ func_0B3A0C(p); if(flag&1) func_0E6A08(p); } }

//@ 0C74C4
void func_0C74C4(int *p,int flag){ if(p){ func_0C7668(p); if(flag&1) func_0E6A08(p); } }

//@ 0EEF04
void func_0EEF04(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EB9E8; func_0EEE64(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 0EEF68
void func_0EEF68(int *p,int flag){ if(p){ *(int *)((char *)p+340) = 0x2EBA00; func_0EF324(p); if(flag&1) func_0E6A08(p); } }

//@ 0F0584
void func_0F0584(int *p,int flag){ if(p){ *(int *)((char *)p+20) = 0x2EBA10; func_0F05DC(p); if(flag&1) func_0E6A08(p); } }

//@ 172154
void func_172154(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EA8F0; func_013734(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1721B0
void func_1721B0(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EA960; func_013734(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 17220C
void func_17220C(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EAA48; func_0141F0(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 172268
void func_172268(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EAAC0; func_0141F0(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1722C4
void func_1722C4(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EAB38; func_0141F0(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 172320
void func_172320(int *p,int flag){ if(p){ *(int *)((char *)p+0) = 0x2EABB0; func_0141F0(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1BB104
void func_1BB104(int *p,int flag){ if(p){ *(int *)((char *)p+8) = 0x2EAE6C; func_080C28((char *)p+136, 2); func_0805D8((char *)p+120, 2); func_0F8B10(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1BB1F4
void func_1BB1F4(int *p,int flag){ if(p){ *(int *)((char *)p+16492) = 0x2EAEEC; func_06D50C(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1BB8CC
void func_1BB8CC(int *p,int flag){ if(p){ *(int *)((char *)p+16504) = 0x2EAFA4; func_0706EC(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1BB9FC
void func_1BB9FC(int *p,int flag){ if(p){ *(int *)((char *)p+16504) = 0x2EAFDC; func_0706EC(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1C2D0C
void func_1C2D0C(int *p,int flag){ if(p){ *(int *)((char *)p+52) = 0x2EB484; func_081614(p, 0); if(flag&1) func_0E6A08(p); } }

//@ 1C2D68
void func_1C2D68(int *p,int flag){ if(p){ *(int *)((char *)p+52) = 0x2EB4D4; func_081614(p, 0); if(flag&1) func_0E6A08(p); } }
