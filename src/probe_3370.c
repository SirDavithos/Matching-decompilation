/* func_00003370: float table lookup scaled by 0.125 (1/8).
 *
 * The 8-byte stride is i*2 on a float array, i.e. the table is pairs of
 * floats and this returns the first of each pair.  Matched at -O2.
 */

extern float str_00269FD0[];

float func_00003370(int i) { return str_00269FD0[i * 2] * 0.125f; }
