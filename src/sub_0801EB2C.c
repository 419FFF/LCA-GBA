#include "common.h"

typedef struct { int a; int b; } E;
extern E D_03005E18[];
extern void sub_0801E910(void);
extern int sub_0801E8F0(void);
extern int sub_0801EB08(int, int, int);
extern int sub_0801E9E0(int);
int sub_0801EB2C(int a, int b, int c)
{
    int d, r, slot;
    sub_0801E910();
    slot = sub_0801E8F0();
    r = sub_0801EB08(a, b, c);
    if (r == -1 || r == c) {
        return sub_0801E9E0(-1);
    }
    d = c - r;
    if (slot != 20)
        D_03005E18[slot].b += d;
    return d;
}
