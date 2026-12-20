#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x14 - 8];
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x50 - 0x1C];
    s32 unk50;
    u8 pad54[0x100 - 0x54];
    u16 unk100;
    u8 pad102[0x138 - 0x102];
    u8 unk138;
} Spr;
typedef struct { u8 pad[0xC]; u32 unkC; } G;
extern vu16 D_03006554;
extern G *D_03000A18;
extern Spr *sub_08003528(s32);
extern void sub_0800431C(Spr *, s32, s32);
extern void sub_08004924(Spr *, void *);
extern void sub_0800BDCC(void);

void sub_0800BF50(void) {
    Spr *s;
    if (D_03006554 != 0) {
        D_03000A18->unkC |= 0x200;
    }
    s = sub_08003528(0);
    s->unk138 |= 4;
    sub_0800431C(s, 0x20D, 0);
    sub_08004924(s, sub_0800BDCC);
    s->unk0 = 0xFFFF9C00;
    s->unk4 = 0x4600;
    s->unk14 = 0x7800;
    s->unk18 = 0x4600;
    s->unk50 = 0;
    s->unk100 = 0;
    s = sub_08003528(0);
    s->unk138 |= 4;
    sub_0800431C(s, 0x20E, 0);
    sub_08004924(s, sub_0800BDCC);
    s->unk0 = 0x15400;
    s->unk4 = 0x6400;
    s->unk14 = 0x7800;
    s->unk18 = 0x6400;
    s->unk50 = 1;
    s->unk100 = 0xF;
    s = sub_08003528(0);
    s->unk138 |= 4;
    sub_0800431C(s, 0x20F, 0);
    sub_08004924(s, sub_0800BDCC);
    s->unk0 = 0xFFFF9C00;
    s->unk4 = 0x8200;
    s->unk14 = 0x7800;
    s->unk18 = 0x8200;
    s->unk50 = 2;
    s->unk100 = 0x1E;
}
