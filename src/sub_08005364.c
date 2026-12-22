#include "common.h"

extern s32 sub_080193AC(s32, s32);
extern u16 sub_0801934C(s16, s16);

void sub_08005364(u8 *o, s32 *t)
{
    s32 d[3];
    s32 v[3];
    s32 dist, ax, az, dx, dz, angle;
    s32 *out;

    d[0] = (dx = (t[0] - *(s32 *)(o + 0x20)) << 8);
    d[2] = (dz = (t[2] - *(s32 *)(o + 0x28)) << 8);
    ax = *(s32 *)(o + 0x20) - t[0];
    if (ax < 0)
        ax = -ax;
    az = *(s32 *)(o + 0x28) - t[2];
    if (az < 0)
        az = -az;
    dist = ax + az;
    if (dist != 0)
    {
        out = v;
        out[0] = sub_080193AC(dx, dist);
        out[2] = sub_080193AC(dz, dist);
        if (!(*(s32 *)(o + 0x64) & 0x20000))
        {
            *(s32 *)(o + 0x2C) = (v[0] * *(s32 *)(o + 0x74)) / 256;
            *(s32 *)(o + 0x34) = (v[2] * *(s32 *)(o + 0x74)) / 256;
        }
        if (v[0] != 0 || v[2] != 0)
        {
            angle = 0x16000 - sub_0801934C(v[0], v[2]);
            angle &= 0xFFFF;
            angle /= 0x4000;
            *(s8 *)(o + 0x13E) = angle;
        }
    }
    else
    {
        *(s32 *)(o + 0x2C) = dist;
        *(s32 *)(o + 0x34) = dist;
    }
}
