#include "common.h"

typedef struct { u8 p0[0x14]; s32 x, y, z; u8 p1[0x24]; s32 vx, vy, vz; u8 p2[0x14]; u32 flags; u8 p3[0xBE]; s8 a; u8 p4[8]; u8 b; u8 p5; u8 c; } O;
extern f64 sub_08019B1C(f64, f64);
extern s32 sub_0801A324(f64);
void sub_08006510(O *o)
{
    if (o->b != 0 && o->a <= 0)
        o->flags |= 0x20000;
    if (o->c != 0 && o->a <= 0) {
        o->flags |= 0x20000;
        return;
    }
    o->x += o->vx;
    o->y += o->vy;
    o->z += o->vz;
    if (o->flags & 0x10000)
        o->vy = sub_0801A324(sub_08019B1C((f64)o->vy, 51.2));
}
