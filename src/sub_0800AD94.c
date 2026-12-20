#include "common.h"

extern void sub_0800A7F8(u32,u32,u32);
void sub_0800AD94(u8 index) {
    u32 *p = *(u32 **)0x03000A18;
    p[3] |= 0x440;
    sub_0800A7F8(index, 1, 0);
    (*(u32 **)0x03000A18)[3] &= 0xfffffbbf;
}
