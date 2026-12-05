/* Multi-call wrappers: two or three straight calls, two calls that
 * forward the first argument, and a null-guarded call that narrows a
 * byte argument.  Verified per entry.
 */

//@ 024EE0
void func_024EE0(int a){ func_02451C(a); func_02487C(a); }

//@ 026BE4
void func_026BE4(int **p, unsigned char v){ int *q=*p; if (q) func_0F5070(q, v); }

//@ 026FAC
void func_026FAC(int **p, unsigned char v){ int *q=*p; if (q) func_0F5070(q, v); }

//@ 027520
void func_027520(int **p, unsigned char v){ int *q=*p; if (q) func_0F5070(q, v); }

//@ 027C94
void func_027C94(int **p, unsigned char v){ int *q=*p; if (q) func_0F5070(q, v); }

//@ 032BBC
void func_032BBC(void){ func_02F768(); func_032824(); }

//@ 07ACB0
void func_07ACB0(int a){ func_0E9034(a); func_0E9690(a); }

//@ 0C36A0
void func_0C36A0(int a){ func_0C3B1C(a); func_0C3A6C(a); }

//@ 0C36CC
void func_0C36CC(int a){ func_0C3C78(a); func_0C3C14(a); }

//@ 12918C
void func_12918C(void){ func_13C27C(); func_1291B8(); func_13C284(); }

//@ 12C670
void func_12C670(void){ func_12BB18(); func_12FF90(); func_12BB34(); }

//@ 12D7B0
void func_12D7B0(void){ func_13C27C(); func_12D994(); func_13C284(); }

//@ 12D7DC
void func_12D7DC(void){ func_13C27C(); func_13C284(); }

//@ 12D800
void func_12D800(void){ func_13C27C(); func_13C284(); }
