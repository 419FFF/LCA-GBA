#include "common.h"

struct G5CE8 { u8 pad[8]; u32 flags; };
struct O5CE8 { u8 pad[0x10E]; u16 angle; u16 pad1; s16 y; u16 pad2; s16 speed; };
extern struct G5CE8 *D_03000A18;
extern s16 D_0801F058[];

static inline s32 Sin5CE8(const s16 *table, s32 a)
{
    table += a;
    return *table;
}

static inline void Move5CE8(u16 *angle, s32 delta)
{
    *angle = (delta + *angle) & 0xFF;
}

void sub_08005CE8(struct O5CE8 *o)
{
    if (D_03000A18->flags & 0x400)
    {
        o->y = (Sin5CE8(D_0801F058, o->angle & 0xFF) >> 1) + 0x100;
        Move5CE8(&o->angle, o->speed / 2);
    }
    else
    {
        o->y = ((Sin5CE8(D_0801F058, o->angle & 0xFF) * 5) >> 5) + 0xE7;
        o->angle = (o->angle + (u16)o->speed) & 0xFF;
    }
}
