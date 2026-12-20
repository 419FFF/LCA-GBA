#include "common.h"

struct E { s32 a, b; u8 pad[0x2C]; };
struct S {
    u8 p0[0xC]; u32 flags; u8 p1[8]; u8 idx; u8 p2[0x1D]; u16 f36; s32 x; s32 y; u8 p3[0x48]; struct E e[4];
};
extern struct S *D_03000A18;
#define R(a) (*(vu16 *)(a))

void sub_0800A1BC(void) {
    struct S *s = D_03000A18;
    u32 fl = s->flags & 0x10;
    if (fl == 0) {
        u16 x = D_03000A18->x - (D_03000A18->e[D_03000A18->idx].a << 4);
        u16 y = D_03000A18->y - (D_03000A18->e[D_03000A18->idx].b << 4);
        R(0x04000010) = x;
        R(0x04000014) = x;
        R(0x04000012) = y;
        R(0x04000016) = y;
        R(0x0400001C) = fl;
        R(0x0400001E) = D_03000A18->f36;
    } else {
        R(0x04000010) = 0;
        R(0x04000012) = 0;
    }
}
