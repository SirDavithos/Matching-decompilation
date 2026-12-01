/* Signed-short setters: sign-extend the 16-bit parameter, then store.
 * Verified at -O2; `//@` names the address for tools/batch.py.
 */

//@ 094260
void func_094260(short *p, signed short v){ p[65] = v; }

//@ 094910
void func_094910(short *p, signed short v){ p[90] = v; }
