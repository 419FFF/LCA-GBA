#include "common.h"

s32 sub_0801E910(s32 x) {
    u32 *p = *(u32 **)0x03006844;
    if (x == *(s16 *)(p[1] + 0xE))
        return *(u32 *)0x03005E0C;
    if (x == *(s16 *)(p[2] + 0xE))
        return *(u32 *)0x03005E10;
    if (x == *(s16 *)(p[3] + 0xE))
        return *(u32 *)0x03005E14;
    return x - 0x20;
}
