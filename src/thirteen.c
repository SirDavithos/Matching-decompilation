/* Framed functions with a small body: call and return zero, store an
 * argument then pass its boolean value on, or pass a sign-extended
 * short plus a pointer offset.  Verified at -O2.
 */

//@ 00B270
void func_00B270(int *p, int v){ p[4] = v; func_00B504(p, v != 0); }

//@ 00BB1C
void func_00BB1C(int *p, int v){ p[3] = v; func_00BB80(p, v != 0); }
