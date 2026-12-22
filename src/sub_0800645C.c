#include "common.h"

struct E645C { s32 a; s32 limit; s32 c; };
struct O645C {
    u8 p0[0x18]; s32 pos;
    u8 p1[0x48 - 0x1C]; s32 vel;
    u8 p2[0xC8 - 0x4C]; struct E645C *tbl;
    u8 p3[0x135 - 0xCC]; u8 idx; u8 last;
};

void sub_0800645C(struct O645C *o)
{
    struct E645C *e = &o->tbl[o->idx];

    if (o->vel < 0 && o->pos < e->limit)
    {
        o->pos = e->limit;
        o->last = o->idx;
    }
    else if (o->vel > 0 && o->pos > e->limit)
    {
        o->pos = e->limit;
        o->last = o->idx;
    }
}
