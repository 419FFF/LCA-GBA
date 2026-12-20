#include "common.h"

typedef struct { u8 p0[32]; s32 x20; s32 x24; u8 p28[256-40]; s16 x100; u8 p102[292-258]; u8 x124; u8 p125[296-293]; u8 x128; u8 p129[312-297]; u8 x138; } Obj;
extern u8 D_03005F95;
extern u8 D_03005F96;
extern u32 D_030009DC;
extern Obj *D_030041B4[];
extern u8 D_08033CC4[];
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_08004924(Obj *, void *);
extern void sub_0800A7F8(u8, s32, s32);
extern u8 sub_0800AC94(void *);
extern void sub_08002E70(void);
extern void sub_08012E6C(void);
void sub_080135D8(void) {
    Obj *o;
    u8 i;
    if (D_03005F95 == 1) {
        D_030009DC = 0;
        sub_0800A7F8(sub_0800AC94(D_08033CC4), 0, 0);
        D_030009DC = (u32)sub_08002E70;
        D_03005F95 = 0;
    }
    o = sub_08003528(0);
    sub_08004924(o, sub_08012E6C);
    sub_0800431C(o, 0x20D, 0);
    o->x138 |= 4;
    o->x20 = 0x30; o->x24 = 0x32;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012E6C);
    sub_0800431C(o, 0x20E, 0);
    o->x138 |= 4;
    o->x20 = 0x74; o->x24 = 0x32;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012E6C);
    sub_0800431C(o, 0x20F, 0);
    o->x138 |= 4;
    o->x20 = 0xB8; o->x24 = 0x32;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012E6C);
    sub_0800431C(o, 0x210, 0);
    o->x138 |= 4;
    o->x20 = 0xDC; o->x24 = 0x32;
    if (D_03005F96 != 0) {
        for (i = 0; i < 2; i++) {
            o = sub_08003528(0);
            o->x138 = 4;
            o->x128 = 0xC;
            o->x100 = i;
            D_030041B4[i] = o;
            sub_0800431C(o, 0x259, 0);
        }
        D_03005F96 = 0;
    }
}
