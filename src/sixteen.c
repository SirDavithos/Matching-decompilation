/* Guarded-call wrappers: load a pointer field, call only when it is
 * non-null (a few also store an address first, gated on a flag bit).
 */

extern char data_002EA780[];
extern char data_002EA790[];

//@ 0062B4
void func_0062B4(int *p){ int *q=*(int **)((char *)p + 80); if (q) func_0116C8(q); }

//@ 006EDC
void func_006EDC(int *p){ int *q=*(int **)((char *)p + 60); if (q) func_0116C8(q); }

//@ 04428C
void func_04428C(int *p){ int *q=*(int **)((char *)p + 252); if (q) func_082D9C(q); }

//@ 074B38
void func_074B38(int *p){ int *q=*(int **)((char *)p + 68); if (q) func_06DABC(q); }

//@ 07844C
void func_07844C(int *p){ int *q=*(int **)((char *)p + 0); if (q) func_078F20(q); }

//@ 078474
void func_078474(int *p){ int *q=*(int **)((char *)p + 0); if (q) func_0788E8(q); }

//@ 07C5E0
void func_07C5E0(int *p){ int *q=*(int **)((char *)p + 28); if (q) func_06F7CC(q); }

//@ 07CA30
void func_07CA30(int *p){ int *q=*(int **)((char *)p + 28); if (q) func_06E894(q); }

//@ 07CF24
void func_07CF24(int *p){ int *q=*(int **)((char *)p + 28); if (q) func_06F7CC(q); }

//@ 1B8654
void func_1B8654(int *p){ int *q=*(int **)((char *)p + 48); if (q) func_038A74(q); }

//@ 1BA178
void func_1BA178(int *p){ int *q=*(int **)((char *)p + 48); if (q) func_067338(q); }
