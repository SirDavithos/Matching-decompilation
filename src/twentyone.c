/* Two-call wrappers that pass a field of the object to a helper and
 * then pass the same field as the fifth argument of a second call.
 * Verified at -O2 with pspsnc.
 */

//@ 1ED644
void func_1ED644(int *p){ func_0FA494(p[11], 86, 0); func_1ED388(p, 1, 13, 144, p[11]); }

//@ 1EE2E4
void func_1EE2E4(int *p){ func_0FA494(p[11], 140, 0); func_1ED388(p, 12, 11, 144, p[11]); }

//@ 1EE334
void func_1EE334(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }

//@ 1EE5F8
void func_1EE5F8(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }

//@ 1EE77C
void func_1EE77C(int *p){ func_0FA494(p[11], 63, 0); func_1ED388(p, 7, 6, 144, p[11]); }

//@ 1EE7CC
void func_1EE7CC(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }

//@ 1EE81C
void func_1EE81C(int *p){ func_0FA494(p[11], 65, 0); func_1ED388(p, 7, 9, 144, p[11]); }

//@ 1EE86C
void func_1EE86C(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }

//@ 1EE8BC
void func_1EE8BC(int *p){ func_0FA494(p[11], 64, 0); func_1ED388(p, 16, 0, 144, p[11]); }

//@ 1F0D4C
void func_1F0D4C(int *p){ func_0FA494(p[11], 71, 0); func_1F0A90(p, 1, 15, 160, p[11]); }

//@ 1F0D9C
void func_1F0D9C(int *p){ func_0FA494(p[11], 72, 0); func_1F0A90(p, 2, 3, 144, p[11]); }

//@ 1F0DEC
void func_1F0DEC(int *p){ func_0FA494(p[11], 34, 0); func_1F0A90(p, 3, 1, 144, p[11]); }

//@ 1F139C
void func_1F139C(int *p){ func_0FA494(p[11], 37, 0); func_1F0A90(p, 11, 9, 144, p[11]); }

//@ 1F13EC
void func_1F13EC(int *p){ func_0FA494(p[11], 74, 0); func_1F0A90(p, 14, 15, 160, p[11]); }

//@ 1F237C
void func_1F237C(int *p){ func_0FA494(p[11], 135, 0); func_1F0A90(p, 8, 9, 144, p[11]); }

//@ 1F2688
void func_1F2688(int *p){ func_0FA494(p[11], 134, 0); func_1F0A90(p, 12, 9, 144, p[11]); }

//@ 1F2A48
void func_1F2A48(int *p){ func_0FA494(p[11], 77, 0); func_1F0A90(p, 14, 15, 160, p[11]); }
