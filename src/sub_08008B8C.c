#include "common.h"

extern u32 *D_03000A1C;
void sub_08008B8C(u8 *a) {
    u32 *p = D_03000A1C;
    if (a[0])
        p[0x64 / 4] |= 0x80;
    else
        p[0x64 / 4] &= ~0x80;
}
