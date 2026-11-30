/* Table and string getters, all matched at the default -O2.
 *
 * This is the 0x1Axx-0x1Fxx region: the same shape as func_00001AE4
 * (`return ptr[i];`), plus a run of functions that return fixed string
 * addresses.  Note that -Xsched=1 does NOT match these; the default
 * scheduler (level 2) is required, which is the opposite of func_00004D5C.
 */

extern void *ptr_0025C928[];
extern void *ptr_0025D008[];
extern void *ptr_002D8BA4[];
extern void *ptr_002D8BF0[];
extern void *ptr_002D8C3C[];
extern void *ptr_002D8C88[];
extern void *ptr_002D8DFC[];

void *func_00001AFC(int i) { return ptr_0025C928[i]; }
void *func_00001B14(int i) { return ptr_0025D008[i]; }

void *func_00001B38(void) { return (void *)0x2699EC; }
void *func_00001B44(void) { return (void *)0x269A14; }
void *func_00001B50(void) { return (void *)0x269A38; }
void *func_00001B5C(void) { return (void *)0x269A68; }
void *func_00001B68(void) { return (void *)0x269A90; }

void *func_00001EB8(int i) { return ptr_002D8BA4[i]; }
void *func_00001ED0(int i) { return ptr_002D8BF0[i]; }
void *func_00001EE8(int i) { return ptr_002D8C3C[i]; }
void *func_00001F00(int i) { return ptr_002D8C88[i]; }
void *func_00001F18(int i) { return ptr_002D8DFC[i]; }

/* The same three-instruction shape (`lui; jr; addiu`) in the later region,
 * where the address has no readable symbol. */
void *func_000E3330(void) { return (void *)0x2E4E80; }
void *func_000E6BEC(void) { return (void *)0x01EBA8; }
void *func_000E99BC(void) { return (void *)0x2A73F0; }
void *func_000EEC78(void) { return (void *)0x011800; }
void *func_00102C34(void) { return (void *)0x2C88B0; }
void *func_00144580(void) { return (void *)0x010264; }
void *func_0014EDB0(void) { return (void *)0x2EA50C; }
