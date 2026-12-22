#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct {
    Vec3 pos; u8 pC[0x64 - 0xC]; u32 unk64; u8 p68[0xC8 - 0x68]; Vec3 *unkC8; u8 pCC[0xE4 - 0xCC];
    u8 subE4[0x106 - 0xE4]; u16 unk106; u8 p108[0x118 - 0x108]; u16 unk118; u16 unk11A; u8 p11C[0x125 - 0x11C];
    u8 unk125; u8 p126[0x13D - 0x126]; u8 unk13D; u8 unk13E;
} Obj;
typedef struct {
    u8 p0[0x1F]; u8 unk1F; u8 p20[0xDC - 0x20]; u8 unkDC; u8 pDD; u8 unkDE[0x100 - 0xDE];
    Vec3 *unk100[4]; Obj *unk110[4]; u8 p120[0x1B8 - 0x120]; Obj *unk1B8;
} Gs;
extern Obj *D_030032B8;
extern Gs *D_03000A18;
extern Obj *D_03000A1C[];
extern Obj *D_030032D0;
extern s16 D_03004334[];
extern Obj *sub_08003528(Vec3 *);
extern s32 sub_0800493C(Obj *, s32);
extern void sub_080115E8(void *, s32);
extern void sub_0800C648(void);
extern void sub_08004924(Obj *, void (*)(void));
extern void sub_08006390(void);

void sub_08006644(void)
{
    Obj *saved = D_030032B8;
    Obj *p;
    u16 i;

    for (i = 0; i < D_03004334[0]; i++) {
        D_03000A1C[i] = D_030032B8 = p = sub_08003528(&saved->unkC8[i]);
        p->unk64 |= 0x400000;
        switch (D_03000A18->unkDE[i]) {
        case 0:
            sub_080115E8(p->subE4, sub_0800493C(p, 1));
            p->unk13D = 0;
            break;
        case 1:
            sub_080115E8(p->subE4, sub_0800493C(p, 3));
            p->unk13D = 1;
            break;
        case 2:
            sub_080115E8(p->subE4, sub_0800493C(p, 2));
            p->unk13D = 2;
            break;
        case 3:
            sub_080115E8(p->subE4, sub_0800493C(p, 0));
            p->unk13D = 3;
            break;
        case 4:
            sub_080115E8(p->subE4, sub_0800493C(p, 4));
            p->unk13D = 4;
            break;
        }
        D_03000A18->unk100[i] = &saved->unkC8[i];
        p->pos = *D_03000A18->unk100[i];
        p->unk13E = 4;
        p->unk106 = i;
        p->unk11A = 0;
        p->unk118 = 1;
        D_03000A18->unk110[i] = p;
        D_03000A18->unkDC++;
    }
    sub_0800C648();
    D_03000A18->unk1F = 0;
    D_030032B8 = saved;
    if (D_03004334[1] + 1 > D_03004334[0])
        D_03000A18->unk1B8 = D_03000A1C[0];
    else
        D_03000A18->unk1B8 = D_03000A1C[D_03004334[1]];
    D_030032D0 = p = sub_08003528(&D_030032B8->unkC8[4]);
    p->unk64 = (p->unk64 & ~0x10000) | 0x400000;
    p->unk125 = 8;
    sub_08004924(p, sub_08006390);
}
