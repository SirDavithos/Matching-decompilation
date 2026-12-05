/* Bounds-checked table lookup with an id assertion. */
extern void func_0E6C4C(unsigned char,char*);

//@ 0C3DAC -O2
int func_0C3DAC(int i){ int r; if(i>=0&&i<0x6A){ int *e=(int*)(0x2E28DC+i*12); func_0E6C4C(i==e[2],(char*)0x295DEE); r=e[1]; } else { func_0E6C4C(0,(char*)0x295DEE); r=0x16; } return r; }

//@ 0C3E1C -O2
int func_0C3E1C(int i){ int r; if(i>=0&&i<0x6A){ int *e=(int*)(0x2E28DC+i*12); func_0E6C4C(i==e[2],(char*)0x295E21); r=e[0]; } else { func_0E6C4C(0,(char*)0x295E21); r=0x5; } return r; }

//@ 0C3E8C -O2
int func_0C3E8C(int i){ int r; if(i>=0&&i<0x14){ int *e=(int*)(0x2E2DD4+i*12); func_0E6C4C(i==e[2],(char*)0x295E5D); r=e[1]; } else { func_0E6C4C(0,(char*)0x295E5D); r=0x8; } return r; }

//@ 0C3EFC -O2
int func_0C3EFC(int i){ int r; if(i>=0&&i<0x14){ int *e=(int*)(0x2E2DD4+i*12); func_0E6C4C(i==e[2],(char*)0x295E8D); r=e[0]; } else { func_0E6C4C(0,(char*)0x295E8D); r=0x5; } return r; }

//@ 0C410C -O2
int func_0C410C(int i){ int r; if(i>=0&&i<0x26){ int *e=(int*)(0x2E0C14+i*12); func_0E6C4C(i==e[2],(char*)0x295FA7); r=e[1]; } else { func_0E6C4C(0,(char*)0x295FA7); r=0x13; } return r; }

//@ 0C417C -O2
int func_0C417C(int i){ int r; if(i>=0&&i<0x26){ int *e=(int*)(0x2E0C14+i*12); func_0E6C4C(i==e[2],(char*)0x295FD9); r=e[0]; } else { func_0E6C4C(0,(char*)0x295FD9); r=0x2; } return r; }
