extern void func_0F2C90(int, int);

void func_00004D5C(int *p)
{
    int i;

    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    for (i = 0; i < 1; i++) {
        func_0F2C90(p[5], 3);
        p[5] = 0;
        p++;
    }
}
