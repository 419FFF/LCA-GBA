#include "common.h"

typedef struct { s32 x, y, z; u8 p0[8]; s32 ox, oy, oz; u8 p1[0x50]; s32 vel; u8 p2[0x9A]; u16 ang; } O;
extern s16 D_0801F258[];
extern s16 D_0801F058[];

void sub_08005C50(O *o)
{
    s32 a, b, v, m;
    v = o->vel;
    a = (v & 0xFF0000) >> 16;
    b = (v & 0xFF00) >> 8;
    a = ((u32)(a * 3) >> 7) + 0x200;
    b = ((u32)(b * 3) >> 7) + 0x200;
    o->ox = o->x + ((D_0801F258[(u8)o->ang] * a) >> 8);
    o->oy = o->y - ((D_0801F058[(u8)o->ang] * a) >> 8);
    m = 0xFF;
    o->oz = o->z + ((D_0801F058[(u8)o->ang] * b) >> 8);
    o->ang = ((v & m) + o->ang) & m;
}
