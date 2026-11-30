/* Three neighbours of func_00004D5C, matched at the default -O2.
 *
 * func_00004D5C itself needs -Xsched=1, but these three are insensitive to
 * the scheduler level, so the 0x4D5C neighbourhood does not prove the whole
 * object was built with one setting.  See README, Stage 5.
 */

void func_00004DB4(int *p, int v) { p[2] = v; }
void func_00004DBC(int *p, int v) { p[3] = v; }
void func_00004DC4(int *p, int v) { p[4] = v; }
