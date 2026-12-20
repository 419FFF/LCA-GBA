#include "common.h"

extern void *sub_08003528(s32);
extern void sub_0800431C(void *, u16, u8);
extern void sub_08004924(void *, s32);

void *sub_08013FF8(u16 a, u16 b, u16 c, u8 d, u8 e, s32 f) {
    s16 x, y;
    void *p = sub_08003528(0);
    x = a;
    *(s32 *)((u8 *)p + 0x14) = x;
    *(s32 *)p = x;
    *(s32 *)((u8 *)p + 0x20) = x;
    y = b;
    *(s32 *)((u8 *)p + 0x18) = y;
    *(s32 *)((u8 *)p + 4) = y;
    *(s32 *)((u8 *)p + 0x24) = y;
    sub_0800431C(p, c, d);
    sub_08004924(p, f);
    *((u8 *)p + 0x128) = e;
    *((u8 *)p + 0x138) = 4;
    return p;
}
