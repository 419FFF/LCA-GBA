#include "common.h"

typedef struct { u8 pad[0x20]; s32 x; s32 y; u8 pad2[0x28]; s32 id; u8 pad3[0xE4]; u8 f138; u8 pad4[5]; u8 f13E; } Obj;
typedef struct { u8 pad[0x110]; Obj *objs[4]; } Holder;
extern s16 D_03004334;
extern Obj *D_030042E0[];
extern Holder *D_03000A18;
extern s32 sub_08003528(s32);
extern void sub_08004924(Obj *, void *);
extern void sub_080143AC(void);

void sub_080145C0(void) {
    s32 y = 0x50;
    s32 t = D_03004334 << 8;
    s32 u = t;
    s32 x = 0x88 - (t / 16);
    u16 i;
    D_030042E0[0] = (Obj *)sub_08003528(0);
    D_030042E0[1] = (Obj *)sub_08003528(0);
    D_030042E0[2] = (Obj *)sub_08003528(0);
    D_030042E0[3] = (Obj *)sub_08003528(0);
    if (u <= 0x7F) x -= 0x10;
    for (i = 0; i < D_03004334; i++) {
        sub_08004924(D_030042E0[i], sub_080143AC);
        D_030042E0[i]->id = i;
        D_030042E0[i]->x = (i << 5) + x;
        D_030042E0[i]->y = y;
        D_030042E0[i]->f13E = 3;
        D_030042E0[i]->f138 |= 4;
        D_03000A18->objs[i] = D_030042E0[i];
    }
}
