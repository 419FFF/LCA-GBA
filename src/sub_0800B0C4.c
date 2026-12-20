#include "common.h"

typedef struct { u8 pad[0x20]; s32 x; s32 y; u8 pad28[0x1C]; s32 f44; s32 f48; u8 pad4C[0x24]; s32 f70; u8 pad74[0x8C]; u16 f100; u8 pad102[0xC]; u16 f10E; u8 pad110[0x17]; u8 f127; } Obj;
typedef struct { u8 pad[0xC]; u32 flags; } Glob;
extern Glob *D_03000A18;
extern s32 *D_030001C4;
extern u8 D_030005CC[];
extern u8 D_08030F98[];
extern s32 D_03003E4C[];
extern s32 sub_08000D58(s32);
extern void sub_080006FC(void *, s32, s32, s32, s32);
extern void sub_08003474(Obj *);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_0801AF24(void *, void *, s32, s32);

void sub_0800B0C4(Obj *o) {
    u32 z = D_03000A18->flags & 0x10;
    if (z != 0) {
        o->x = -0x40;
        o->f10E = 0;
        return;
    }
    if (o->f127 != 0) sub_0800431C(o, o->f70, 0xF);
    o->x = o->f44;
    o->y = o->f48;
    sub_0801AF24(D_030005CC, D_08030F98, sub_08000D58(0x58), D_030001C4[o->f100]);
    sub_080006FC(D_030005CC, 3, (s16)(o->y / 16), 0xF, z);
    if (D_030001C4[o->f100] == 0) {
        sub_08003474(o);
        D_03003E4C[o->f100 - 0x40] = 0;
    }
}
