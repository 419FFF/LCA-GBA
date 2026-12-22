#include "common.h"

struct O5B0C { u8 p0[0x20]; s32 x; u8 p1[4]; s32 z; s32 vx; u8 p2[4]; s32 vz; u8 p3[0x3C]; s32 spd; u8 p4[0xC6]; s8 dir; };
struct T5B0C { u8 p0[0x20]; s32 x; u8 p1[4]; s32 z; };
extern struct T5B0C *D_03000A1C;
extern s32 sub_080193AC(s32, s32);
extern u16 sub_0801934C(s16, s16);

void sub_08005B0C(struct O5B0C *o)
{
    s32 d[3];
    s32 v[3];
    s32 dist, ax, az, dx, dz;
    s32 *out;
    s32 angle;

    d[0] = (dx = (o->x - D_03000A1C->x) << 8);
    d[2] = (dz = (o->z - D_03000A1C->z) << 8);
    ax = D_03000A1C->x - o->x;
    if (ax < 0)
        ax = -ax;
    az = D_03000A1C->z - o->z;
    if (az < 0)
        az = -az;
    dist = ax + az;
    out = v;
    out[0] = sub_080193AC(dx, dist);
    out[2] = sub_080193AC(dz, dist);
    o->vx = (v[0] * o->spd) / 256;
    o->vz = (v[2] * o->spd) / 256;
    angle = 0x16000 - sub_0801934C(v[0], v[2]);
    angle &= 0xFFFF;
    angle /= 0x4000;
    o->dir = angle;
}
