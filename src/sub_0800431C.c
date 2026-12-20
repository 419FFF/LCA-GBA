#include "common.h"

typedef struct G { u8 p0[0x17C]; s32 base; u8 p1[0x184 - 0x180]; s32 *tbl; } G;
typedef struct Obj {
    u8 p0[0x64]; u32 flags; u8 p1[0x8C - 0x68]; void *anim; u8 p2[0xBC - 0x90]; s32 e; u8 p3[0xD0 - 0xC0]; s32 d0;
    u8 p4[0x102 - 0xD4]; u16 w102; u8 p5[0x12C - 0x104]; u8 c12C; u8 c12D; u8 c12E; u8 p6[0x132 - 0x12F]; u8 c132;
    u8 p7[0x13E - 0x133]; s8 c13E;
} Obj;
extern G *D_03000A18;
extern u8 D_0801EEC8[];
extern u8 D_0801EF28[];
u8 sub_0800AC14(s32 *);
s32 sub_0800AC20(s32 *);

void sub_0800431C(Obj *o, s32 idx, u8 v) {
    s32 sp;
    sp = D_03000A18->base + D_03000A18->tbl[idx];
    o->c132 = 0;
    o->c12E = v;
    o->c12C = sub_0800AC14(&sp);
    o->c12D = sub_0800AC14(&sp);
    if ((sub_0800AC20(&sp) << 16) != 0)
        o->flags |= 1;
    else
        o->flags &= ~1;
    o->d0 = sp;
    sp += (o->c12C * 8 + 0x28) * o->c13E;
    o->e = sp + o->c12C * 8;
    if ((o->w102 >> 8) >= o->c12C) {
        o->w102 = 0;
        o->c132 = 1;
    }
    switch (o->c12D) {
    case 4:
        o->anim = D_0801EF28;
        break;
    case 8:
        o->anim = D_0801EEC8;
        break;
    default:
        o->anim = D_0801EF28;
        break;
    }
}
