#include "common.h"

extern void sub_0801EB2C(int, const void *, int);
extern void sub_0801EE40(void);
extern u32 D_03005E08;
extern u8 D_02000000;
extern u8 D_0840A8A0;
s32 sub_0801ECB0(s32 n) {
    u32 base;
    if (D_03005E08 == 0)
        D_03005E08 = (u32)&D_02000000;
    base = D_03005E08;
    if (base + n > (u32)__builtin_frame_address(0)) {
        sub_0801EB2C(1, &D_0840A8A0, 0x20);
        sub_0801EE40();
    }
    D_03005E08 = D_03005E08 + n;
    return base;
}
