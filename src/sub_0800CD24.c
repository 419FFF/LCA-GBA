#include "common.h"

typedef struct {
    u8 p0[0x20]; s32 unk20; s32 unk24; u8 p28[0x64 - 0x28]; u32 unk64; u32 unk68; u32 unk6C; u32 unk70;
    u8 p74[0x102 - 0x74]; u16 unk102; u8 p104[0x112 - 0x104]; u16 unk112; u16 unk114; u8 p116[0x127 - 0x116];
    u8 unk127; u8 unk128; u8 p129[6]; u8 unk12F; u8 unk130; u8 p131[2]; u8 unk133;
} Obj;
typedef struct { u16 unk0; u8 p2[0x1D]; u8 unk1F; u8 p20[0x14]; u16 unk34; } Gs;
extern Obj *D_03000A1C[];
extern Gs *D_03000A18;
extern u16 D_03003FF4;
extern u8 D_03005EE0;
extern s16 D_0801F058[];
extern void sub_08002EEC(s32);
extern void sub_08003474(Obj *);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_0800492C(Obj *, void (*)(void));
extern void sub_0800CBF8(Obj *);
extern void sub_0800D2B0(Obj *);
extern void sub_08005DF4(void);

void sub_0800CD24(Obj *o)
{
    s32 j = 0;
    s32 i = 0;
    s32 s;

    D_03000A1C[i]->unk128 = 0;
    if (D_03003FF4 >= 240.0)
        D_03005EE0 = 1;
    else
        D_03003FF4++;

    if ((D_03000A1C[0]->unk64 & 0x200) && j == 0) {
        if (D_03005EE0 != 0) {
            Gs *g;
            D_03000A1C[i]->unk130 = 0;
            D_03000A1C[i]->unk102 = 0;
            D_03000A1C[i]->unk12F = 1;
            D_03000A1C[i]->unk64 &= ~0x200;
            sub_0800D2B0(D_03000A1C[i]);
            D_03000A1C[i]->unk112 = D_03000A1C[i]->unk128;
            D_03000A1C[i]->unk114 = 0x78;
            sub_0800492C(D_03000A1C[i], sub_08005DF4);
            sub_08003474(o);
            sub_08002EEC(1);
            g = D_03000A18;
            g->unk1F = D_03005EE0 = 0;
            g->unk34 = 0;
        }
        return;
    }
    if (o->unk127 != 0 && !(D_03000A1C[0]->unk64 & 0x200)) {
        o->unk128 = 0xC;
        o->unk20 = 0x78;
        o->unk24 = 0x50;
        sub_0800431C(o, 0x267, 0);
        o->unk133 = 1;
        o->unk68 |= 0x300;
    }
    s = D_0801F058[o->unk6C & 0xFF];
    o->unk112 = 0x100 - (s >> 1);
    o->unk6C = (o->unk6C + 1) & 0xFF;
    o->unk24 = ((D_0801F058[o->unk70 & 0xFF] * 5) >> 6) + 0x50;
    o->unk70 = (o->unk70 + 4) & 0xFF;
    if (D_03000A1C[i]->unk64 & 0x200)
        D_03000A1C[i]->unk64 &= ~0x200;
    if (D_03005EE0 != 0 && D_03000A18->unk34 > 0x77) {
        if (D_03000A18->unk0 <= 0xF)
            D_03000A18->unk0++;
        if (D_03000A18->unk0 == 0x10) {
            sub_08003474(o);
            sub_0800CBF8(D_03000A1C[i]);
            D_03000A18->unk34 = 0;
            D_03000A1C[i]->unk112 = D_03000A1C[i]->unk128;
            D_03000A1C[i]->unk114 = 0x78;
            sub_0800492C(D_03000A1C[i], sub_08005DF4);
            D_03003FF4 = 0;
            D_03005EE0 = 0;
        }
    } else {
        D_03000A18->unk34++;
    }
}
