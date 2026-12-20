#include "common.h"

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    s32 unk24;
    u8 pad28[0x6C - 0x28];
    s32 unk6C;
    s32 unk70;
    u8 pad74[4];
    s32 unk78;
    s32 unk7C;
    u8 pad80[0x100 - 0x80];
    u16 unk100;
    u8 pad102[0x10E - 0x102];
    s16 unk10E;
    u8 pad110[0x127 - 0x110];
    u8 unk127;
} Obj;
typedef struct { u8 pad[0xC]; u32 unkC; } Flg;
extern Flg *D_03000A18;
extern s32 **D_030001C4;
extern u8 D_03003E46;
extern s32 D_03003E4C[];
extern u8 D_03003FB2[];
extern s16 D_0801F058[];
extern void sub_08003474(Obj *);
extern void sub_0800431C(Obj *, s32, s32);

void sub_0800AFB4(Obj *o) {
    s32 r;
    if (D_03000A18->unkC & 0x10) {
        o->unk20 = -0x40;
        o->unk10E = 0;
        return;
    }
    if (o->unk127 != 0) {
        sub_0800431C(o, o->unk70, 0xF);
    }
    r = ((s32 *)D_030001C4)[o->unk100];
    if (r == 0) {
        if (o->unk10E > -0x40) {
            s32 d = D_0801F058[o->unk10E & 0xFF] / 16;
            d += 10;
            o->unk20 = d + o->unk6C;
            o->unk10E -= 5;
        } else {
            D_03003E46 = o->unk24;
            sub_08003474(o);
            D_03003E4C[o->unk100 - 0x40] = r;
            D_03003FB2[o->unk7C + o->unk78 * 6] = r;
        }
    } else {
        if (o->unk10E <= 0x7F) {
            s32 d = D_0801F058[o->unk10E & 0xFF] / 16;
            d += 10;
            o->unk20 = d + o->unk6C;
            o->unk10E += 5;
        }
    }
}
