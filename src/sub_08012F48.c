#include "common.h"

typedef struct { u8 pad[0x20]; s32 x; s32 y; u8 pad2[0x138-0x28]; u8 flags; } Obj;
extern u8 D_03005F95;
extern void *D_030009DC;
extern u8 *D_03000A18;
extern u8 D_030041BC;
extern u8 D_08033C98[];
Obj *sub_08003528(s32);
int sub_0800431C(void *, s32, s32);
int sub_08004924(void *, void *);
int sub_0800A7F8(u8, u8, s32);
u8 sub_0800AC94(void *);
extern void sub_08002E70(void);
extern void sub_08012DBC(void);
extern void sub_08012EE4(void);

void sub_08012F48(void) {
    Obj *o;
    u8 t = D_03005F95;
    if (t == 0) {
        D_030009DC = 0;
        sub_0800A7F8(sub_0800AC94(D_08033C98), *(u8 *)(D_03000A18 + 0x20), 0);
        D_030009DC = sub_08002E70;
        *(u8 *)(D_03000A18 + 0x20) = t;
        D_03005F95 = 1;
    }
    D_030041BC = 4;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012DBC);
    o->flags |= 4;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x20D, 0);
    o->flags |= 4;
    o->x = 0x6C; o->y = 0x64;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x25E, 0);
    o->flags |= 4;
    o->x = 0x8F; o->y = 0x61;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x20E, 0);
    o->flags |= 4;
    o->x = 0x8A; o->y = 0x7B;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x25E, 0);
    o->flags |= 4;
    o->x = 0xAF; o->y = 0x78;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x20F, 0);
    o->flags |= 4;
    o->x = 0xA9; o->y = 0x93;
    o = sub_08003528(0);
    sub_08004924(o, sub_08012EE4);
    sub_0800431C(o, 0x210, 0);
    o->flags |= 4;
    o->x = 0xCD; o->y = 0x93;
}
