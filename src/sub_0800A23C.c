#include "common.h"

struct V_A23C {
    s32 x, y, z;
};
struct Obj_A23C {
    struct V_A23C v0;
    u8 pC[8];
    struct V_A23C v14;
    struct V_A23C v20;
    u8 p2C[0x58 - 0x2C];
    s32 f58;
    u8 p5C[4];
    s32 f60;
    u32 f64;
    u8 p68[0x10];
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    u8 p8C[0xC];
    struct Obj_A23C *next;
    u8 p9C[0xC];
    struct Obj_A23C *fA8;
    u8 pAC[8];
    struct Obj_A23C *fB4;
    u8 pB8[0xC];
    u8 *fC4;
    struct V_A23C *fC8;
    u8 pCC[0x106 - 0xCC];
    u16 f106;
    u16 f108;
    u8 p10A[0x128 - 0x10A];
    u8 f128;
    u8 f129;
    u8 p12A[5];
    u8 f12F;
    u8 p130[4];
    u8 f134;
    u8 p135[4];
    u8 f139;
    u8 f13A;
    u8 p13B[3];
    u8 f13E;
};
struct G_A23C {
    u8 p0[0x1A];
    u8 f1A;
    u8 p1B[0x5C - 0x1B];
    struct V_A23C v5C;
    u8 p68[0x168 - 0x68];
    u8 *f168;
};
struct S_A23C {
    u8 p0[0x1D0];
    s32 f1D0;
};
struct M_A23C {
    u32 a;
    s32 stride;
};
extern u16 D_03003D34;
extern struct Obj_A23C *D_030032B8;
extern struct Obj_A23C *D_030032B0;
extern struct Obj_A23C *D_03000A1C;
extern struct G_A23C *D_03000A18;
extern struct S_A23C *D_030001C4;
extern struct M_A23C *D_03003D3C;
extern u8 *D_03003D40;
extern struct Obj_A23C *sub_08003528(s32);
extern void sub_080048BC(struct Obj_A23C *, struct V_A23C *);
extern s32 sub_0800493C(struct Obj_A23C *, s32);
extern void sub_080049B4(struct Obj_A23C *);
extern void sub_080115E8(void *, s32);

static inline s32 TileAt(s32 px, s32 pz)
{
    s32 x = ((px >> 8) + 4) >> 3;
    s32 z = ((pz >> 8) + 4) >> 3;
    s32 idx = (x + z) >> 1;

    idx += (x - z) * D_03003D3C->stride;
    return D_03003D40[idx] & 0x7F;
}

void sub_0800A23C(u32 *p)
{
    u32 n;
    u32 i;
    struct Obj_A23C *o;
    struct Obj_A23C *b;

    D_03003D34 = 0;
    n = *p++;
    for (i = 0; i < n; i++)
    {
        s32 f58 = *p++;
        s32 cnt = *p++;
        u16 h;
        s32 link;
        s32 parent;

        D_030032B8 = sub_08003528(0);
        o = D_030032B8;
        o->f58 = f58;
        D_030032B8->fC8 = (struct V_A23C *)p;
        o->v20 = *(struct V_A23C *)p;
        o->v14 = o->v20;
        o->v0 = o->v14;
        p += cnt * 3;
        o->f134 = cnt;
        h = *((u16 *)p)++;
        o->f129 = h;
        o->f128 = h;
        h = *((u16 *)p)++;
        o->f13E = h;
        o->fC4 = (u8 *)p;
        p += 4;
        o->f106 = *(u8 *)p;
        p++;
        o->f78 = *p++;
        o->f7C = *p++;
        link = *p++;
        o->f80 = link;
        parent = *p++;
        o->f84 = parent;
        o->f108 = D_03003D34;
        o->f64 |= 4;
        if (o->f84 > 0)
        {
            sub_080049B4(o);
            o->f13A = 1;
            o->f64 |= 0x400;
        }
        D_030001C4->f1D0 = 0;
        sub_080115E8((u8 *)o + 0xE4, sub_0800493C(o, o->f58));
        if (D_030001C4->f1D0 != 0)
            o->f64 |= 8;
        D_030001C4->f1D0 = 0;
        o->f60 = -TileAt(o->v20.x, o->v20.z) << 11;
        o->f88 = o->f60;
        o->f139 = 0;
        if (o->v20.y == o->f60)
            o->f12F = 1;
        sub_080048BC(o, &o->v20);
        if (D_03000A18->f1A != 5)
            sub_080049B4(o);
        D_03003D34++;
    }
    if (D_03000A1C != 0)
    {
        D_03000A18->v5C = D_03000A1C->v20;
        D_03000A1C->f12F = 1;
    }
    D_03000A18->f168 = (u8 *)p;
    for (o = D_030032B0; o != 0; o = o->next)
    {
        for (b = D_030032B0; b != 0; b = b->next)
        {
            if (o->f80 == b->f108)
                o->fA8 = b;
        }
    }
    for (o = D_030032B0; o != 0; o = o->next)
    {
        if (o->f84 > 0)
        {
            for (b = D_030032B0; b != 0; b = b->next)
            {
                if (o->f84 == b->f108)
                    o->fB4 = b;
            }
        }
    }
}
