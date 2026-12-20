#include "common.h"

typedef struct { s32 f0; s32 f4; u8 p8[0xC]; s32 f14; s32 f18; u8 p1C[4]; s32 f20; s32 f24; u8 p28[0x48]; s32 f70; u8 p74[0x8C]; s16 f100; u8 p102[0x26]; u8 f128; u8 p129[0xF]; u8 f138; } Obj;
typedef struct { u8 pad[0x14]; u8 f14; u8 pad15[0x141]; u8 f156[8]; } Glob;
extern Glob *D_03000A18;
extern u8 D_03005F93;
extern u8 D_03005F92;
extern u16 D_030009D0;
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_08004924(Obj *, void *);
extern void sub_0800AC60(u8, void *);
extern void sub_080130D4(void);

void sub_08013A14(void) {
    u16 i = 0;
    s32 k;
    D_03005F93 = 0;
    sub_0800AC60(D_03000A18->f14, D_03000A18->f156);
    k = 0x60;
    do {
        s32 x = (s32)((i * 0x280000) + 0x280000) >> 16;
        Obj *o = sub_08003528(0);
        s32 v;
        o->f14 = x;
        o->f0 = x;
        o->f20 = x;
        o->f18 = k;
        o->f4 = k;
        o->f24 = k;
        sub_0800431C(o, 0xF0, 0x1E);
        sub_08004924(o, sub_080130D4);
        o->f128 = 0;
        o->f138 = 4;
        o->f100 = (s8)D_03005F93++;
        v = D_03000A18->f156[i] - 0x30;
        o->f70 = v;
        if (v <= 4) { if (v < 0) v = 0; } else v = 4;
        o->f70 = v;
        i++;
    } while (i <= 4);
    D_03005F93 = 0;
    D_03005F92 = 0;
    D_030009D0 &= 0xFC00;
}
