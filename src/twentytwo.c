/* Guarded release helpers: if a field is set, pass it to a function
 * and clear it plus a neighbouring word.  Verified at -O2 with pspsnc.
 */

//@ 015404
void func_015404(int **p){ if(p[0]){ func_0E6A2C(p[0]); p[0]=0; p[1]=0; } }

//@ 0155FC
void func_0155FC(int **p){ if(p[0]){ func_0FD744(p[0]); p[0]=0; p[1]=0; } }

//@ 0157D8
void func_0157D8(int **p){ if(p[0]){ func_0E6A2C(p[0]); p[0]=0; p[1]=0; } }

//@ 019B18
void func_019B18(int **p){ if(p[0]){ func_0E6A2C(p[0]); p[0]=0; p[1]=0; } }
