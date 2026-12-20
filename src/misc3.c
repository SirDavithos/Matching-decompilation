/* One-off helpers: calls, constructors, table getters, float wrappers and
 * field/struct initialisers that matched no larger family.
 */

extern void func_1C3C4C(void*,int,int,unsigned char);
extern int func_1F78A0(void);
extern void func_1F78D0(int);
extern void func_0CF2E4(void*);
extern char jtbl_000010C0[];
extern char jtbl_00000750[];
extern void func_001FAC(int);
extern void func_0020FC(int);
extern float func_003370(float);
extern int ptr_002D89A8[];
extern int ptr_002D95B4[];
extern int ptr_002DC058[];
extern int ptr_002DC294[];
extern void func_0F9A48(int,int,int);
extern signed char jtbl_0001CC70[];
extern void func_0C6B28(int*);
extern void func_0C7388(int*);
extern void func_1E7158(int,int,int,int,int);
extern void func_0F5064(int);
extern char data_002EB780[];
extern void func_0D4750(int*);
extern void func_0FDC78(int,char*,int);
extern int func_0FDB88(char*,int,int);
extern void func_0E70D0(char*);
extern int func_1F7260(void);
extern char jtbl_0001EBA8[];
extern void func_0EA728(char*,int);
extern char jtbl_0001EBD8[];
extern int func_15F700(char*);
extern int func_1F7268(void);
extern int func_1F7728(void);
extern char data_002EB7F8[];
typedef struct N { struct N *prev; struct N *next; } N;
extern int func_0E7780(char*,char*);
extern int jtbl_0001F5A8[];
extern char func_01FFC0[];
extern int func_0EA290(void);
extern void func_1F7690(int*);
extern char data_002EB9A8[];
extern int func_0E6C44(void);
extern float data_002E564C;
extern void func_0EEE48(int*);
extern char data_002EB9E8[];
extern void func_1162C4(char*,char*,int);
extern void func_116468(char*,char*);
extern void func_10EA20(int);
extern char data_002EBA30[];
extern void func_0F24DC(int,int,int);
extern void func_0F3CDC(int*,unsigned char);
extern void func_0F5070(int*,int);
extern void func_0FA494(char*,char*);
extern void func_0FD178(char*,int);
extern void func_102C08(int,int,int);
extern void func_10295C(char*,int,int);
extern void func_101ECC(char*,int);
extern void func_102500(char*,int);
extern void func_1006FC(int,int,int,int);
extern void func_102A38(char*,int,int,int);
extern void func_102C34(char*);
extern void func_105F44(int,int,int);
extern float data_002E8DD0[];
extern int data_002E8DDC;
extern int data_002E8DE0;
extern void func_165120(int,int,int,int,int);
extern int jtbl_000026AC[];
extern int data_002E8E10;
extern int data_002E8E14;
extern void func_1158CC(int);
extern float func_115884(float);
extern void func_11E1A0(char*,float,float,float);
extern float jtbl_000A69A8[];
extern float jtbl_000A6AA0[];
extern void func_165804(int);
extern void func_1657C8(int,int,int);
extern void func_115F58(char*,int);
extern int data_002E8F4C;
extern int data_002E8F50;
extern int data_002E8F80;
extern char data_002E8F90[];
extern void func_122638(int);
extern void func_157E1C(int,int,int,int,int,int,int,int);
extern int data_002EA5E8;
extern void func_15F804(char*,int,int,int);
extern void func_005430(int,int);
extern int data_002EA87C;
extern char jtbl_000011D0[];
extern char jtbl_00001258[];
extern void func_00EDC0(int);
extern void func_1F7288(int,int);
extern void func_0FC730(int);
extern void func_0605F8(int*,int);
extern void func_062C60(int*,int);
extern void func_0687D8(int*,int);
extern void func_00CDA0(int,int,int);
extern void func_00E8D8(int,int);
extern char jtbl_0001CE34[];
extern void func_00FB78(int,int,int);
extern int func_0E6C3C();
extern void func_0F507C(char*,int,int);
extern char jtbl_0001CE38[];
extern int data_0026E1FC[];
extern char data_002EA880[];
extern char data_002EA9D0[];
extern void func_02EA50(int*);
extern char data_002EAD64[];
extern void func_157838(char*);
extern char jtbl_00000288[];
extern char jtbl_000004D0[];
extern char jtbl_0001D1E8[];
extern char jtbl_0001D4E8[];
extern void func_046D24(int*);
extern void func_06DEE8(int,int,int);
extern void func_07D818(int*);
extern char data_002EB344[];
extern void func_0808F8(int*,int,int,int);
extern void func_0EF45C(int,int,int);
extern void func_0F0C48(char*,int,int,int);
extern void func_1164CC(char*,char*);
extern void func_1C4E68(int,int,int,int,int,int);
extern void func_084354(char*);
extern void func_1C64DC(int,int,int,int);
extern void func_084698(char*);
extern void func_1C77A0(int,int,int,int);
extern void func_1C7C50(int,int,int);
extern void func_086958(char*);
extern void func_086550(char*,int);
extern void func_08655C(char*,int);
extern void func_086580(char*,int,int);
extern void func_086904(char*,int,int,unsigned char);
extern void func_086618(char*,int,int,unsigned char,int,int);
extern void func_0868E0(char*,int,int,int);
extern void func_0864D8(char*,int,int);
extern void func_086924(char*,int);
extern void func_086944(char*,int);
extern void func_1C9A50(int,int,int,int);
extern void func_1CA2EC(int,int,int,int);
extern int func_1CA780(char*);

//@ 086904 -O2
void func_086904_impl(int **p,int a,int b,unsigned char c){ func_1C3C4C(*p,a,b,c); }

//@ 1C1808 -O2
void func_1C1808(int *p){ int *q=*(int**)((char*)p+0x3C); int *v=(int*)(*(int*)((char*)q+0x34)+0x10); ((void(*)(char*))v[1])((char*)q+*(short*)v); }

//@ 0E127C -O2
void func_0E127C(int *p,int v){ int r=func_1F78A0(); p[0xEFC/4]=v; func_1F78D0(r); }

//@ 1D1290 -O2
int *func_1D1290(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_000010C0; p[8]=0; return p; }

//@ 19CFB8 -O2
int *func_19CFB8(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_00000750; p[8]=0; p[9]=0; return p; }

//@ 000350 -O2
void func_000350(void){ *(char*)0x2D46E0 = 1; }

//@ 0004CC -O2
void *func_0004CC(char *p){ ((void**)p)[1]=(void*)0x2EA780; p[0]=1; return p; }

//@ 000A9C -O2
void *func_000A9C(void **p){ p[0]=(void*)0x2EA790; return p; }

//@ 01163C -O2
void func_01163C(int *p){ p[6]=2; p[9]=0; }

//@ 0159B0 -O2
void *func_0159B0(char *p){ *(int*)p=0; ((int*)p)[1]=0; p[8]=0; return p; }

//@ 019EE4 -O2
void func_019EE4(int *p,int a){ ((char*)p)[8] = (p[1]^a)==0; }

//@ 001E48 -O2
int func_001E48(int i){ func_001FAC(i); return ptr_002D89A8[i]; }

//@ 001F30 -O2
int func_001F30(int i){ func_0020FC(i); return ptr_002D95B4[i]; }

//@ 0033CC -O2
float func_0033CC(float x){ return x * func_003370(x); }

//@ 00342C -O2
float func_00342C(float x){ return x / func_003370(x); }

//@ 00A8BC -O2
void *func_00A8BC(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; p[4]=2; p[5]=5; p[6]=0; p[7]=0; ((char*)p)[0x20]=0; return p; }

//@ 00B6A8 -O2
void *func_00B6A8(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; p[4]=0; p[5]=-1; ((char*)p)[0x18]=0; return p; }

//@ 00CA20 -O2
void func_00CA20(int a){ func_00CDA0(a,0,0); }

//@ 00E4DC -O2
void *func_00E4DC(int *p){ p[0]=0; p[1]=100; ((float*)p)[2]=0.01f; p[3]=0; return p; }

//@ 00E928 -O2
void func_00E928(int a,int n){ func_00E8D8(a,n*100); }

//@ 00EE70 -O2
void func_00EE70(int *p,float *s){ ((float*)p)[5]=s[0]; ((float*)p)[6]=s[1]; ((float*)p)[7]=0.0f; }

//@ 00EE8C -O2
void func_00EE8C(int *p,float *s){ ((float*)p)[8]=s[0]; ((float*)p)[9]=s[1]; ((float*)p)[10]=0.0f; }

//@ 00F500 -O2
void *func_00F500(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; p[4]=*(int*)jtbl_0001CE34; return p; }

//@ 00FB10 -O2
void func_00FB10(int a){ func_00FB78(a,1,0); }

//@ 011B08 -O2
void func_011B08(void){ *(int*)jtbl_0001CE38 = (int)(float)func_0E6C3C(); }

//@ 01370C -O2
void *func_01370C(int *p){ p[0]=(int)data_002EA880; p[1]=0; p[2]=0; p[3]=2; p[4]=0; return p; }

//@ 013B24 -O2
void func_013B24(int *p,int v){ int *q=*(int**)p; p[3]=v; int *t=(int*)((char*)q+0x30); ((void(*)(char*))t[1])((char*)p+*(short*)t); }

//@ 0141D0 -O2
void *func_0141D0(int *p){ p[0]=(int)data_002EA9D0; p[1]=0; p[2]=0; p[3]=0; return p; }

//@ 01CA00 -O2
void func_01CA00(char *a,unsigned char b){ func_0F507C(a+0x55C,data_0026E1FC[0],b); }

//@ 02CFFC -O2
int func_02CFFC(int **p){ return p[0][2]; } int *func_02D008(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; } int *func_02D01C(int *p){ p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 02E890 -O2
void *func_02E890(int *p){ p[9]=0; p[10]=0; p[11]=0; func_02EA50(p); return p; }

//@ 0302E0 -O2
void *func_0302E0(int *p,int v){ p[1]=(int)data_002EAD64; p[0]=v; return p; }

//@ 02CB18 -O2
void func_02CB18(void){ *(void**)jtbl_0001D1E8=(void*)jtbl_00000288; func_157838((char*)0x2DA0DC); }

//@ 02E860 -O2
void func_02E860(void){ *(void**)jtbl_0001D4E8=(void*)jtbl_000004D0; func_157838((char*)0x2DA468); }

//@ 035C44 -O2
int func_035C44(int a,int b){ return b>=0 && b<4; }

//@ 0361A4 -O2
void func_0361A4(int **p,unsigned char c){ ((char*)*p)[0xE] = c & 0xFF; }

//@ 03FE84 -O2
int func_03FE84(int *p){ return p[0xA0]!=p[0xA1]; }

//@ 042ED0 -O2
void *func_042ED0(int *p){ p[0]=0; p[1]=1; p[2]=0; return p; }

//@ 046AA4 -O2
void *func_046AA4(int *p,int a,int b){ p[0]=0; p[1]=0; p[2]=b; p[3]=a; func_046D24(p); return p; }

//@ 0496B8 -O2
void func_0496B8(char *p,unsigned char c){ ((char*)(p+0x10000))[-0x543C] = c; }

//@ 04A894 -O2
void func_04A894(char *p,unsigned char c){ ((char*)p)[0x90]=c; ((int*)p)[0x23]=func_0E6C3C(c)*15; }

//@ 070534 -O2
void func_070534(int *p,int v){ int *q=*(int**)((char*)p+0x406C); *(int*)((char*)p+0x4070)=v; int *t=(int*)((char*)q+0x20); ((void(*)(char*))t[1])((char*)p+*(short*)t); }

//@ 070628 -O2
void func_070628(int a){ func_06DEE8(a,1,0x53); }

//@ 07EA3C -O2
void *func_07EA3C(int *p){ func_07D818(p); p[2]=(int)data_002EB344; return p; }

//@ 080F34 -O2
void func_080F34(int *p,int a,int b){ p[4]=a; p[5]=b; func_0808F8(p,a,b,1); }

//@ 083E00 -O2
void func_083E00(int *p,int a){ func_0EF45C(p[0x17],a,0); }

//@ 084710 -O2
void func_084710(char *p,unsigned char a,unsigned char b,unsigned char c){ func_0F0C48(p+0x13C,a,b,c); }

//@ 084738 -O2
void func_084738(char *p){ char *q=p+0x10; func_1164CC(q,q); }

//@ 086124 -O2
void func_086124(int **p,int a,int b,int c,int d,unsigned char e){ func_1C4E68((int)*p,a,b,c,d,e); }

//@ 086144 -O2
void func_086144(int **p){ func_084354((char*)*p+0x70); }

//@ 086240 -O2
void func_086240(int **p,int a,int b){ ((int*)*p)[0x14C]=a; ((int*)*p)[0x14D]=b; }

//@ 08655C -O2
void func_08655C_impl(int **p,int a){ int *q=*p; q[0x150]=a; q[0x151]=0; }

//@ 08656C -O2
void func_08656C(int **p,unsigned char c){ ((char*)*p)[0x522] = c & 0xFF; }

//@ 086924 -O2
void func_086924_impl(int **p){ func_084698((char*)*p+0x70); }

//@ 086944 -O2
void func_086944_impl(int **p,unsigned char c){ ((char*)*p)[0x56B] = c & 0xFF; }

//@ 086E08 -O2
void func_086E08(int **p,int a,int b,unsigned char c){ func_1C77A0((int)*p,a,b,c); }

//@ 0870CC -O2
void func_0870CC(int **p,int a,unsigned char b){ func_1C7C50((int)*p,a,b); }

//@ 08731C -O2
int func_08731C(int **p,unsigned char c){ int *q=*p; unsigned char o=((unsigned char*)q)[0x30]; ((unsigned char*)q)[0x30]=c; return o; }

//@ 087330 -O2
void func_087330(int **p,int i){ func_086958((char*)*p + i*4 + 0x38); }

//@ 087358 -O2
void func_087358(int **p,int i,int v){ func_086550((char*)*p + i*4 + 0x38,v); }

//@ 087384 -O2
void func_087384(int **p,int i,int v){ func_08655C((char*)*p + i*4 + 0x38,v); }

//@ 0873B0 -O2
void func_0873B0(int **p,int i,int v,int w){ func_086580((char*)*p + i*4 + 0x38,v,w); }

//@ 0873E0 -O2
void func_0873E0(int **p,int i,int v,unsigned char c){ func_086904((char*)*p + i*4 + 0x38,3,v,c); }

//@ 087410 -O2
void func_087410(int **p,int i,int v,unsigned char c,int e){ func_086618((char*)*p + i*4 + 0x38,7,v,c,0,e); }

//@ 087448 -O2
void func_087448(int **p,int i,int v,unsigned char c,int e){ func_086618((char*)*p + i*4 + 0x38,4,v,c,1,e); }

//@ 0874FC -O2
void func_0874FC(int **p,int i,int v,unsigned char c,int e){ func_086618((char*)*p + i*4 + 0x38,6,v,c,0,e); }

//@ 087534 -O2
void func_087534(int **p,int i,unsigned char b,unsigned char c){ func_0868E0((char*)*p + i*4 + 0x38,2,b,c); }

//@ 087568 -O2
void func_087568(int **p,int i,unsigned char b,unsigned char c){ func_0864D8((char*)*p + i*4 + 0x38,b,c); }

//@ 087630 -O2
void func_087630(int **p,int i,int v){ func_086924((char*)*p + i*4 + 0x38,v); }

//@ 08765C -O2
void func_08765C(int **p,int i,unsigned char c){ func_086944((char*)*p + i*4 + 0x38,c); }

//@ 08834C -O2
void func_08834C(int **p,int a,int b,unsigned char c){ func_1C9A50((int)*p,a,b,c); }

//@ 088D70 -O2
int func_088D70(int **p){ return func_1CA780((char*)*p+0x254)+1 != 0; }

//@ 08A2E4 -O2
void func_08A2E4(int **p,int i,int v){ ((int*)((char*)*p + i*4))[0x11]=v; }

//@ 08A7A8 -O2
void func_08A7A8(int a){ func_0F9A48(a,0,8); }

//@ 08B530 -O2
int func_08B530(char *p,signed char i){ return ((signed char*)p)[0x64C+i]; }

//@ 08B5D8 -O2
int func_08B5D8(int u,signed char i){ return ptr_002DC058[i]; }

//@ 08B5F8 -O2
int func_08B5F8(int u,int i){ return ptr_002DC294[i]; }

//@ 091230 -O2
float func_091230(float *a,float *b){ return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }

//@ 0916EC -O2
void func_0916EC(char *p,signed char a,signed char b){ ((signed char*)p)[0x20]=a; ((signed char*)p)[0x21]=b; }

//@ 091778 -O2
void *func_091778(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; p[4]=0; p[5]=0; return p; }

//@ 0935C4 -O2
void func_0935C4(char *p,signed char a,int b){ ((signed char*)p)[0xC6]=a; ((int*)p)[0x32]=b; }

//@ 0943E4 -O2
void func_0943E4(char *p,signed char a,signed char b,signed char c){ p[0xB7]=1; p[0xB8]=a; p[0xBA]=b; p[0xBB]=c; }

//@ 0948C8 -O2
void func_0948C8(int u,signed char a,signed char b){ jtbl_0001CC70[a + b*18] = 1; }

//@ 0A1BA8 -O2
void *func_0A1BA8(int *p){ p[0]=0; ((char*)p)[4]=0; return p; }

//@ 0A3220 -O2
void func_0A3220(char *p){ p[0x15]=1; p[0x16]=1; }

//@ 0B2D28 -O2
void func_0B2D28(int *p,int i,int v){ ((int*)((char*)p+i*4))[0x1E]=v; }

//@ 0B3A98 -O2
void func_0B3A98(int a){ func_0F9A48(a,0,8); }

//@ 0C67E4 -O2
void *func_0C67E4(int *p){ p[0]=0; ((char*)p)[4]=0; ((char*)p)[5]=0; func_0C6B28(p); return p; }

//@ 0C748C -O2
void *func_0C748C(int *p){ p[0]=0; p[1]=0; p[2]=0; p[3]=0; func_0C7388(p); return p; }

//@ 0CD034 -O2
void func_0CD034(unsigned char c){ *(char*)0x2E46E0 = c; }

//@ 0CD050 -O2
void func_0CD050(int x){ *(int*)0x2E46E4 = x*1000000; }

//@ 0CD078 -O2
void func_0CD078(int x){ *(int*)0x2E46E8 = x*1000000; }

//@ 0CFF90 -O2
void func_0CFF90(int **p,int b,int c){ func_1E7158((int)*p,b,0,0xE40,c); }

//@ 0CFFB8 -O2
void func_0CFFB8(int **p){ func_0F5064(((int*)*p)[1]); }

//@ 0D1AAC -O2
void *func_0D1AAC(int *p){ p[3]=(int)data_002EB780; p[0]=0; p[1]=0; p[2]=0; return p; }

//@ 0D4590 -O2
void func_0D4590(int *p,int v){ p[8]=v; func_0D4750(p); }

//@ 0DB6C0 -O2
int func_0DB6C0(int *p){ int e=p[0x8D]; int *b=(int*)((char*)p+0x700); return b[e*37+3]; }

//@ 0DB6F0 -O2
int func_0DB6F0(int *p,int v){ return v == *p; }

//@ 0DC184 -O2
void func_0DC184(int *p){ int v=p[0x185E]; p[0x185A]=0; p[0x185F]=v; p[0x185B]=0; }

//@ 0DE04C -O2
void func_0DE04C(char *p,int i,int a,int b){ int *q=(int*)(p+i*20); q[5]=a; q[4]=b; }

//@ 0DE800 -O2
int func_0DE800(int **p){ return ((int*)*p)[0x148A] & 1; }

//@ 0DE810 -O2
void func_0DE810(int **p){ int *q=(int*)((char*)*p+0x5228); *q &= ~1; }

//@ 0DEDA0 -O2
int func_0DEDA0(int **p,int i){ return *(signed char*)((char*)*p + i + 0x2140); }

//@ 0DEDB0 -O2
void func_0DEDB0(int **p,unsigned char c){ int *q=(int*)((char*)*p+0x418); *q = (*q & ~0x20) | ((c&1)<<5); }

//@ 0DEDF0 -O2
void func_0DEDF0(int **p,unsigned char c){ int *q=(int*)((char*)*p+0x418); *q = (*q & ~0x10) | ((c&1)<<4); }

//@ 0DEED0 -O2
void func_0DEED0(int **p,int a){ func_0FDC78((char*)*p+0xC3C,a,10); }

//@ 0DF22C -O2
void func_0DF22C(int **p){ int *q=*p; if(++q[4] >= 3) q[4]=0; }

//@ 0DFB78 -O2
void func_0DFB78(int **p,int a){ func_0FDC78(a,(char*)*p+0x5228,0x7520); }

//@ 0DFBA0 -O2
int func_0DFBA0(int **p,int a){ return func_0FDB88((char*)*p+0x5228,a,0x7520) == 0; }

//@ 0DFD04 -O2
void func_0DFD04(int **p){ *(char*)*p = 1; }

//@ 0E0064 -O2
int func_0E0064(int a){ return a != 0 && a != 3; }

//@ 0E035C -O2
void func_0E035C(int *p,int v){ p[0x82] |= v; }

//@ 0E036C -O2
void func_0E036C(int *p,int v){ p[0x82] &= ~v; }

//@ 0E1CFC -O2
void func_0E1CFC(int **p){ func_0E70D0((char*)*p+0x10); }

//@ 0E23E4 -O2
int func_0E23E4(void){ return *(int*)0x2E4E48 != 0; }

//@ 0E49A8 -O2
int func_0E49A8(void){ return func_1F7260() == 1; }

//@ 0E6A08 -O2
void func_0E6A08(int a){ func_0EA728(jtbl_0001EBA8,a); }

//@ 0E6A2C -O2
void func_0E6A2C(int a){ func_0EA728(jtbl_0001EBA8,a); }

//@ 0E6D2C -O2
int func_0E6D2C(void){ return func_15F700((char*)0x1EBE0) & 0x7FFFFFFF; }

//@ 0E6D58 -O2
void func_0E6D58(void){ *(int*)jtbl_0001EBD8 = func_1F7728(); }

//@ 0E6E68 -O2
void func_0E6E68(void){ *(char*)0x2E5101 = func_1F7268() != 0; }

//@ 0E6FB8 -O2
void *func_0E6FB8(int *p,int a,int b){ p[4]=(int)data_002EB7F8; p[0]=0; p[1]=0; p[2]=b; p[3]=a; return p; }

//@ 0E7028 -O2
void func_0E7028(int *p){ char *t=(char*)((int*)p)[4]+0x18; short o=*(short*)t; void (*fn)(char*)=((void(**)(char*))t)[1]; fn((char*)p+o); }

//@ 0E71F4 -O2
int func_0E71F4(void){ return jtbl_0001F5A8[*(int*)0x2E5118]; }

//@ 0E7718 -O2
void func_0E7718(char *p){ func_0E7780(p,p+0x88); }

//@ 0E77F4 -O2
void func_0E77F4(int u,N *n){ N *next=n->next; n->prev->next=next; next->prev=n->prev; n->prev=0; n->next=0; }

//@ 0E7898 -O2
void *func_0E7898(int *p,int v){ p[0]=v; p[1]=v; return p; }

//@ 0E9034 -O2
void func_0E9034(int e){ ((char*)func_01FFC0)[e*152+8]=0; }

//@ 0E94DC -O2
int func_0E94DC(void){ return *(int*)(*(int*)0x2E51F4 + 0x104) == 1; }

//@ 0EA060 -O2
void func_0EA060(int *p,int a,int b,int c,unsigned char d){ p[1]=a; p[2]=b; p[5]=c; ((char*)p)[0x18]=d; }

//@ 0EA2E0 -O2
int func_0EA2E0(void){ return func_0EA290() != 0; }

//@ 0EAE34 -O2
int *func_0EAE34(int u,int *e){ int *v=*(int**)e; int *q=*(int**)(e+1); v[1]=(int)q; q[0]=*(int*)e; v[2]=e[2]+v[2]+0x10; return v; }

//@ 0EAF28 -O2
void func_0EAF28(int *p,unsigned char c){ p[3]=(p[3]&0xFFFF00FF)|(c<<8); }

//@ 0EAF4C -O2
void func_0EAF4C(int *p){ p[3] |= 1; }

//@ 0EAF5C -O2
void func_0EAF5C(int *p){ p[3] &= ~1; }

//@ 0EC10C -O2
void func_0EC10C(int u,unsigned char c){ *(char*)0x2E5204 = c; }

//@ 0EC2B0 -O2
void func_0EC2B0(int *p,int a,int b,int c,int d,int e,int g,int h,int i){ p[0x161]=a; p[0x162]=b; p[0x163]=b; p[0x165]=c; p[0x166]=d; p[0x167]=d; p[0x169]=e; p[0x16A]=g; p[0x16B]=g; p[0x16D]=h; p[0x16E]=i; p[0x16F]=i; }

//@ 0ECB1C -O2
int *func_0ECB1C(int **p){ func_1F7690(*p); return *p; }

//@ 0ECCDC -O2
void *func_0ECCDC(int *p){ p[4]=(int)data_002EB9A8; p[0]=0; ((char*)p)[4]=0; ((char*)p)[5]=0; ((char*)p)[6]=0; p[2]=0; p[3]=0; return p; }

//@ 0ECF58 -O2
void func_0ECF58(int **p,float a,float b,float c,float d){ ((float*)*p)[10]=a; ((float*)*p)[11]=b; ((float*)*p)[12]=c; ((float*)*p)[13]=d; }

//@ 0ED1AC -O2
char *func_0ED1AC(int **p){ char *q=(char*)*p; int e=((int*)q)[0x3D0]; return q + e*240 + 0x40; }

//@ 0ED9CC -O2
void func_0ED9CC(void){ *(int*)0x2E5638 = func_1F7728(); }

//@ 0EDF5C -O2
void func_0EDF5C(float *p,float a,float b){ p[1]=a; p[2]=b; ((char*)p)[0x28]=0; }

//@ 0EDF6C -O2
void func_0EDF6C(int *p,int a,int b,int c,int d){ p[4]=a; p[5]=b; p[6]=c; p[7]=d; }

//@ 0EDFC0 -O2
void func_0EDFC0(float *p,float a,float b){ p[8]=a; p[9]=b; ((char*)p)[0x28]=0; }

//@ 0EE668 -O2
void func_0EE668(void){ data_002E564C = 1.0f / (float)func_0E6C44(); }

//@ 0EEAB4 -O2
unsigned char *func_0EEAB4(unsigned char *p,unsigned short v){ *p++ = v >> 8; *p = v & 0xFF; return p + 1; }

//@ 0EEB14 -O2
unsigned char *func_0EEB14(unsigned char *in,unsigned short *out){ unsigned short hi = (unsigned short)((*in++ << 8) & 0xFF00); unsigned short v = hi | (*in++ & 0xFF); *out = (unsigned short)v; return in; }

//@ 0EEED0 -O2
int *func_0EEED0(int *p){ func_0EEE48(p); p[2] = (int)data_002EB9E8; return p; }

//@ 0EF67C -O2
void func_0EF67C(float *p,int v){ p[0x43]=(float)v; ((char*)p)[0x49]=1; }

//@ 0EFA24 -O2
void func_0EFA24(char *p,float x){ func_1162C4(p+0x60,p+0x60,(int)(x*182.04443f)); }

//@ 0EFB04 -O2
void func_0EFB04(float *p,float a,float b,float c){ p[0x38]=a; p[0x39]=b; p[0x3A]=c; func_116468((char*)p+0x60,(char*)p+0x60); }

//@ 0EFCFC -O2
void func_0EFCFC(int *p){ int *q=*p; p[0xF]=q[0xA]; p[0x10]=q[0xB]; p[0xE]=q[0xC]; }

//@ 0F0BEC -O2
void *func_0F0BEC(unsigned char *p){ ((int*)p)[2]=(int)data_002EBA30; p[4]=0xFF; p[5]=0xFF; p[6]=0xFF; p[7]=0xFF; return p; }

//@ 0F0C48 -O2
void func_0F0C48_impl(char *p,unsigned char a,unsigned char b,unsigned char c){ p[4]=a; p[5]=b; p[6]=c; }

//@ 0F0CA0 -O2
void func_0F0CA0(int **p){ func_10EA20(*p); *(int*)0x2E5688 = 0; }

//@ 0F194C -O2
int func_0F194C(int *p,int i){ return p[1] + i*64; }

//@ 0F1BDC -O2
void func_0F1BDC(float *p){ p[0]=1.0f; p[1]=0.0f; p[2]=0.0f; p[3]=1.0f; p[4]=0.0f; p[5]=0.0f; p[6]=1.0f; p[7]=1.0f; p[8]=1.0f; p[9]=1.0f; }

//@ 0F1C14 -O2
void func_0F1C14(float *p){ p[0]=1.0f; p[1]=0.0f; p[2]=0.0f; p[3]=1.0f; p[4]=0.0f; p[5]=0.0f; }

//@ 0F1C3C -O2
void func_0F1C3C(float *p,float a,float b,float c,float d,float e,float g){ p[0]=a; p[1]=b; p[2]=c; p[3]=d; p[4]=e; p[5]=g; }

//@ 0F1DC4 -O2
void func_0F1DC4(int *p,int a,int b,int i){ func_0F24DC(p[i],a,b); }

//@ 0F28A8 -O2
int func_0F28A8(int *p,int v){ int base=p[8]; int *q=(int*)((char*)p+p[10]*4); p[8]=base+v; return q[6]+base; }

//@ 0F37DC -O2
void func_0F37DC(float *p,float a,float b,float c,float d,float e,float g){ p[2]=a; p[3]=b; p[4]=c; p[5]=d; p[6]=e; p[7]=g; }

//@ 0F40B4 -O2
void func_0F40B4(int *p,unsigned char c){ func_0F3CDC(p,c); }

//@ 0F516C -O2
void func_0F516C(int *p){ p[0x11]=1; func_0F5070(p,1); }

//@ 0FAD64 -O2
void func_0FAD64(char *p,char *q){ func_0FA494(p,q+0x20); }

//@ 0FAE90 -O2
void func_0FAE90(float *p,float *a,float *b){ *a=p[0x27]; *b=p[0x28]; }

//@ 0FD200 -O2
void func_0FD200(int a){ func_0FD178((char*)*(int*)0x2E8574,a); }

//@ 0FD62C -O2
void func_0FD62C(int a){ func_102C08(a,0,10); }

//@ 0FD64C -O2
void func_0FD64C(int a,int b){ func_10295C((char*)*(int*)0x2E8574,a,b); }

//@ 0FD720 -O2
void func_0FD720(int a){ func_101ECC((char*)*(int*)0x2E8574,a); }

//@ 0FD744 -O2
void func_0FD744(int a){ func_102500((char*)*(int*)0x2E8574,a); }

//@ 0FD778 -O2
int func_0FD778(void){ int *g=*(int**)0x2E8574; int v=g[0x16]*1103515245+12345; g[0x16]=v; return v&0x7FFFFFFF; }

//@ 1006D4 -O2
void func_1006D4(int *p,int a,int b){ func_1006FC(p[0x15],(int)p,a,b); }

//@ 102C08 -O2
void func_102C08(int a,int b,int c){ func_102A38((char*)*(int*)0x2E8574,a,b,c); }

//@ 102C40 -O2
void func_102C40(void){ func_102C34((char*)*(int*)0x2E8574); }

//@ 105D24 -O2
void func_105D24(int a){ func_105F44(0,a,0); }

//@ 10A6A4 -O2
void func_10A6A4(float a,float b,float c){ data_002E8DD0[0]=a; data_002E8DD0[1]=b; data_002E8DD0[2]=c; }

//@ 10AFB8 -O2
void func_10AFB8(int a,int b){ data_002E8DDC=a; data_002E8DE0=b; }

//@ 10B214 -O2
void func_10B214(void){ *(int*)0x2E8DE4 = 1; }

//@ 10CAF8 -O2
void func_10CAF8(int a,int b,int c){ func_165120(a, jtbl_000026AC[0] | 0x800000, c, 0, b); }

//@ 10CB28 -O2
void func_10CB28(void){ data_002E8E14 = 0; data_002E8E10 = -1; }

//@ 11665C -O2
void func_11665C(int *p,int a,int b){ p[0]=b; p[2]=a; p[3]=a; p[1]=0; func_1158CC(a); }

//@ 116688 -O2
void func_116688(int *p){ int a=p[2]; p[1]=0; p[3]=a; func_1158CC(a); }

//@ 117434 -O2
void func_117434(float *o,float *i,float s){ o[0]=i[0]*s; o[1]=i[1]*s; o[2]=i[2]*s; }

//@ 11745C -O2
void func_11745C(float *o,float *a,float *b){ o[0]=a[0]-b[0]; o[1]=a[1]-b[1]; o[2]=a[2]-b[2]; }

//@ 1175A0 -O2
void func_1175A0(float *p,float a,float b,float c){ p[0]=a; p[1]=b; p[2]=c; p[3]=1.0f; }

//@ 1175FC -O2
float func_1175FC(float *a,float *b){ return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }

//@ 11762C -O2
float func_11762C(float *p){ return func_115884(p[0]*p[0]+p[1]*p[1]+p[2]*p[2]); }

//@ 117664 -O2
float func_117664(float *p){ return p[0]*p[0]+p[1]*p[1]+p[2]*p[2]; }

//@ 117688 -O2
void func_117688(float *o,float *i,float s){ float x=i[0]*s; float y=i[1]*s; float z=i[2]*s; o[0]=x; o[1]=y; o[2]=z; o[3]=1.0f; }

//@ 117778 -O2
void func_117778(float *o,float *i){ o[0]=i[12]; o[1]=i[13]; o[2]=i[14]; o[3]=1.0f; }

//@ 11DCCC -O2
void func_11DCCC(float *p){ func_11E1A0((char*)p+0x70,p[0x21],p[0x22],p[0x23]); }

//@ 11EF28 -O2
void func_11EF28(float a,float b){ jtbl_000A69A8[1]=a; jtbl_000A69A8[0]=b; jtbl_000A6AA0[1]=a; jtbl_000A6AA0[0]=b; }

//@ 11F4B4 -O2
void func_11F4B4(int a){ *(int*)0x2E8F58 = a; func_165804(a); }

//@ 11F50C -O2
void func_11F50C(int a,int b,int c){ data_002E8F4C=a; data_002E8F50=b; *(int*)0x2E8F54=c; func_1657C8(a,b,c); }

//@ 11F53C -O2
void func_11F53C(int a){ func_115F58(data_002E8F90,a); }

//@ 11F560 -O2
int func_11F560(int i){ return i*164+8; }

//@ 11F70C -O2
int func_11F70C(int a){ data_002E8F80=a; return 1; }

//@ 1228A4 -O2
void func_1228A4(int a,int b,int c){ func_122638(a*10007 + b*7 + c); }

//@ 1228D8 -O2
void func_1228D8(int a,int b){ func_122638(a*7 + b); }

//@ 157FA4 -O2
void func_157FA4(int a,int b,int c,int d,int e){ func_157E1C(a,b,c,d,e,0,0,data_002EA5E8); }

//@ 15837C -O2
float func_15837C(float x){ unsigned u=*(unsigned*)&x & 0x7FFFFFFFu; return *(float*)&u; }

//@ 1595EC -O2
int func_1595EC(float x){ unsigned u=*(unsigned*)&x & 0x7FFFFFFFu; return (u - 0x7F800000u) >> 31; }

//@ 15CF48 -O2
int func_15CF48(float x){ unsigned u=*(unsigned*)&x & 0x7FFFFFFFu; return (0x7F800000u - u) >> 31; }

//@ 15D130 -O2
float func_15D130(float x,float y){ unsigned u=(*(unsigned*)&x & 0x7FFFFFFFu) | (*(unsigned*)&y & 0x80000000u); return *(float*)&u; }

//@ 15F9B8 -O2
void func_15F9B8(int a,int b,int c){ func_15F804((char*)*(int*)0x2E8574,a,b,c); }

//@ 171F3C -O2
void func_171F3C(void){ func_005430(data_002EA87C,3); data_002EA87C=0; }

//@ 1DBCAC -O2
int *func_1DBCAC(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_000011D0; p[8]=0; return p; }

//@ 1DF638 -O2
int *func_1DF638(int *p){ func_0CF2E4(p); p[7]=(int)jtbl_00001258; p[8]=0; return p; }

//@ 00ECCC -O2
void func_00ECCC(int *p){ if(--p[0x2C]<0) p[0x2B]=1; func_00EDC0((int)p); }

//@ 0588CC -O2
void func_0588CC(int **p,unsigned char v){ if(*p) func_0F507C((char*)*p,0xB10,v); }

//@ 0588F8 -O2
void func_0588F8(int **p,unsigned char v){ if(*p) func_0F507C((char*)*p,0xB0F,v); }

//@ 060048 -O2
void func_060048(int *p){ if(--p[0x32]<=0) func_0605F8(p,1); }

//@ 062770 -O2
void func_062770(int *p){ if(--p[0x14]<=0) func_062C60(p,1); }

//@ 068280 -O2
void func_068280(int *p){ if(--p[0x10]<=0){ p[0x10]=20; func_0687D8(p,1); } }

//@ 0682D0 -O2
void func_0682D0(int *p){ if(--p[0x10]<=0){ p[0xB3]=p[0x36]; func_0687D8(p,3); } }

//@ 0C808C -O2
int func_0C808C(int *p){ if(p[6]) func_1F7288(p[6],0); return 0; }
//@ 0FD55C -O2
void func_0FD55C(void){ for(;;) func_0FC730(1); }

//@ 0FD574 -O2
int func_0FD574(int a){ return a<0 ? -a : a; }

//@ 0FE084 -O2
int func_0FE084(char *s){ char *p=s; while(*s) s++; return s-p; }
