#include "common.h"

typedef struct { u32 flags; u32 v4; u32 p8; u32 pC; u32 p10; } St;
extern St D_030047DC;
extern u32 D_03005BC4;
s32 sub_08019358(s32, s32);
void sub_08018810(void);
void sub_08019304(void);
void sub_08017FE0(u32 a) {
    s32 q;
    vu32 *reg;
    if (a > 0xA440) a = 0xA440;
    D_030047DC.v4 = a;
    D_030047DC.p10 = ((sub_08019358(a, 0x3C) + 8) >> 4) << 4;
    if (D_03005BC4 & 1) sub_08018810();
    if (D_030047DC.flags & 1) {
        q = sub_08019358(0x1000000, a);
        reg = (vu32 *)0x04000100;
        *reg = (u16)(-q) | 0x800000;
    }
    sub_08019304();
}
