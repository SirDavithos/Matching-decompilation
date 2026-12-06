/* Zero-fill wrappers compiled by SN Systems pspsnc. */

extern void func_0FDF7C(void*, int, int);

//@ 0FA790 -O2
void f(int *p){ func_0FDF7C((char*)p+0xBC, 0, 0xAA0); }

//@ 0FB964 -O2
int *f(int *p){ func_0FDF7C(p, 0, 0xCC); return p; }
