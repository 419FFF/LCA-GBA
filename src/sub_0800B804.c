#include "common.h"

struct Obj_B804 {
    u8 pad0[0x20];
    s32 x;
    s32 y;
    u8 pad28[0x40];
    u32 flags;
    u8 pad6C[0x30];
    struct Obj_B804 *child;
    u8 padA0[0x60];
    u16 unk100;
    u8 pad102[0x10];
    u16 unk112;
    u8 pad114[0x13];
    u8 unk127;
    u8 unk128;
    u8 pad129[0xA];
    u8 unk133;
    u8 pad134[4];
    u8 unk138;
};
struct G_B804 {
    u8 pad0[8];
    u32 unk8;
    u32 flags;
    u8 pad10[0xA];
    u8 unk1A;
    u8 pad1B[0xB];
    u8 unk26;
    u8 pad27[0xD];
    u16 unk34;
    u8 pad36[0xA7];
    u8 unkDD;
    u8 padDE[0x16];
    u16 unkF4;
};
struct T_B804 {
    u32 unk0;
    u32 timer;
};
struct S_B804 {
    u8 pad0[0x190];
    s32 unk190;
};
extern struct T_B804 *D_030001C8;
extern struct S_B804 *D_030001C4;
extern struct G_B804 *D_03000A18;
extern u32 D_030009D8;
extern u8 D_03003E44;
extern u8 D_03003E45;
extern u8 D_03005EDD;
extern u32 D_03003FC0;
extern s16 D_0801F058[];
extern u16 D_080310CC[];
extern struct Obj_B804 *sub_08003528(s32);
extern void sub_0800431C();
extern void sub_08004924();
extern void sub_0800B440(void);
extern void sub_0800B4E8(void);
extern void sub_0800B5B4(void);
extern void sub_0800B718(void);
extern u32 sub_08019558(u32, u32);
extern u32 sub_080195D0(u32, u32);

void sub_0800B804(struct Obj_B804 *a)
{
    u32 t = D_030001C8->timer;
    u32 secs = sub_080195D0(sub_08019558(t, 60), 60);
    u32 mins = sub_08019558(t, 600);
    u32 digit;
    u8 half;

    if (a->unk127)
    {
        struct Obj_B804 *o;

        a->unk133 = 1;
        a->flags |= 0x300;
        a->x = 0xBA;
        a->y = 0x14;
        a->unk128 = 0xD;
        a->child = sub_08003528(0);
        a->child->x = 0xD2;
        a->child->y = 0x14;
        a->child->unk138 |= 4;
        a->child->unk128 = 0xD;
        sub_0800431C(a->child, 0x1D6, 0);
        o = sub_08003528(0);
        sub_08004924(o, sub_0800B4E8);
        o->unk138 |= 4;
        o = sub_08003528(0);
        sub_08004924(o, sub_0800B5B4);
        o->unk138 |= 4;
    }
    if (D_03000A18->flags & 0x100)
    {
        a->unk112 = 0x100 - D_0801F058[(u8)a->unk100] * 0x60 / 0x100;
        a->unk100 += 0xC;
        if (a->unk100 > 0x7F)
        {
            a->unk100 = 0;
            D_03000A18->flags &= ~0x100;
        }
    }
    else
    {
        a->unk112 = 0x100;
    }
    if (D_03000A18->unk34 == 0 && (D_03000A18->flags & 0x218) == 0x200
        && D_030001C4->unk190 == 0 && !(D_03000A18->unk8 & 0x10))
    {
        if (D_030001C8->timer != 0)
        {
            if (D_03000A18->unk1A == 5)
            {
                if (!(D_030009D8 & 1))
                    D_030001C8->timer--;
                if (D_030001C8->timer == 0)
                    sub_0800B718();
            }
            else
            {
                if (!(D_030009D8 & D_03000A18->unk26))
                    D_030001C8->timer--;
            }
        }
        else
        {
            if (D_03000A18->unk1A == 5)
            {
                D_03000A18->unkDD = 4;
                D_03000A18->unkF4 = 0x78;
            }
            else
            {
                D_03000A18->unk1A = 2;
            }
        }
    }
    digit = sub_080195D0(secs, 10);
    half = digit >> 1;
    if (digit == 9 && D_03005EDD == 0 && !(D_03000A18->flags & 0x10)
        && !(D_03000A18->unk8 & 0x10) && digit != D_03003FC0)
    {
        struct Obj_B804 *o = sub_08003528(0);

        sub_08004924(o, sub_0800B440);
        o->unk138 |= 4;
        D_03005EDD = 1;
    }
    D_03003FC0 = digit;
    sub_0800431C(a, D_080310CC[half], 0x40);
    D_03003E45 = sub_080195D0(secs, 10);
    D_03003E44 = mins;
}
