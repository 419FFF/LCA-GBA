#include "common.h"

typedef struct { u16 x0; u8 pad2[2]; s32 x4; u8 pad8[8]; s16 x10; s16 x12; } Item;
typedef struct { u8 pad0[4]; void (*x4)(void); void (*x8)(void); Item *xC; u8 x10; } M;
typedef struct { u8 pad0[0x20]; s32 x20; s32 x24; u8 pad28[0x10E - 0x28]; u16 x10E; } Spr;
typedef struct { Spr *a; Spr *b; } SP;
typedef struct { u8 pad[0x1A]; u8 x1A; } G;
extern M *D_0300410C;
extern s8 D_03004110;
extern u8 D_03005F94;
extern M D_0300609C;
extern SP D_030041B4;
extern G *D_03000A18;
extern s16 D_0801F058[];
extern void sub_0801321C(void);
extern u32 sub_0801AFC0(s32);
extern void sub_080006FC(s32, s32, s32, s32, s32);
extern void _call_via_r0_08019370(void (*)(void));

void sub_0801345C(void)
{
    u16 w = 0;
    s32 pos[3];
    Spr *s0;
    Spr *s1;
    s32 t;

    if (D_0300410C != 0)
    {
        u8 i;
        sub_0801321C();
        if (D_0300410C->x4 != 0 && D_03005F94 != 0)
        {
            D_0300410C->x4();
            D_03005F94 = 0;
        }
        if (D_0300410C->x8 != 0)
            _call_via_r0_08019370(D_0300410C->x8);
        for (i = 0; i < D_0300410C->x10; i++)
        {
            s32 sel = D_03004110;
            s32 color = 0xE;
            u16 f;
            if (i == sel)
                color = 0xF;
            f = D_0300410C->xC[i].x0 & 4;
            if (f == 0)
            {
                if (i == sel)
                {
                    pos[1] = (u16)D_0300410C->xC[i].x12;
                    w = sub_0801AFC0(D_0300410C->xC[i].x4) + 2;
                }
                sub_080006FC(D_0300410C->xC[i].x4, D_0300410C->xC[i].x10, D_0300410C->xC[i].x12, color, f);
            }
        }
    }
    else
    {
        D_0300410C = &D_0300609C;
        D_03005F94 = 1;
    }
    pos[0] = 0xF - (w >> 1);
    s0 = D_030041B4.a;
    s0->x24 = 0xC8;
    s1 = D_030041B4.b;
    s1->x24 = 0xC8;
    if (D_0300410C->x10 != 0 && D_03000A18->x1A == 0 && D_0300410C != &D_0300609C)
    {
        t = D_0801F058[(u8)s0->x10E];
        if (t < 0)
            t += 0x3F;
        s0->x20 = pos[0] * 8 - (t >> 6);
        s0->x24 = pos[1] * 8 + 2;
        s1->x20 = (pos[0] + w) * 8 + (t >> 6) - 4;
        s1->x24 = pos[1] * 8 + 2;
        s0->x10E += 5;
        D_030041B4.a->x10E &= 0x7F;
    }
}
