#include "common.h"

typedef struct G { u8 p0[0x162]; u16 w162; u8 p1[0x17C - 0x164]; s32 base; u8 p2[0x184 - 0x180]; s32 *tbl; } G;
typedef struct Obj {
    s32 x, y; u8 p0[0x20 - 8]; s32 x2, y2; u8 p1[0x50 - 0x28]; s32 f50, f54;
    u8 p2[0x102 - 0x58]; u16 w102; u8 p3[0x122 - 0x104]; u8 c122; u8 p4[0x128 - 0x123]; u8 c128;
    u8 p5[0x138 - 0x129]; u8 c138;
} Obj;
extern G *D_03000A18;
extern u16 D_03003FF8, D_03003FFC, D_0300402C;
Obj *sub_08003528(s32);
void sub_0800431C(Obj *, s32, s32);
u8 sub_0800AC14(s32 *);
u16 sub_0800AC20(s32 *);

Obj *sub_0800F85C(s32 x, s32 y, u8 c, s32 id, s32 n) {
    s32 sp;
    u8 m;
    u16 i;
    Obj *o = sub_08003528(0);
    o->c138 |= 4;
    o->w102 = n << 8;
    sub_0800431C(o, id, 0);
    o->x = x;
    o->x2 = x;
    o->y = y;
    o->y2 = y;
    o->c128 = c;
    o->c122 = 1;
    i = id;
    m = n;
    sp = D_03000A18->base + D_03000A18->tbl[i];
    sub_0800AC14(&sp);
    sub_0800AC14(&sp);
    sub_0800AC20(&sp);
    sp += m * 8;
    o->f50 = sub_0800AC20(&sp);
    if ((s16)n == D_03003FFC - 1)
        o->f54 = 1;
    if (id == D_03000A18->w162 && o->f50 != D_0300402C)
        D_03003FF8++;
    return o;
}
