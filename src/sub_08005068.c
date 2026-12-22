#include "common.h"

struct O5068 { u8 pad[0x20]; s32 x; s32 y; s32 z; u8 p2C[0x18]; s32 f44; s32 f48; s32 f4C; u8 p50[0x24]; s32 f74; u8 p78[0xC6]; s8 f13E; };
extern u16 sub_0801934C(s16, s16);
extern s32 sub_080193AC(s32, s32);
extern int abs(int);

void sub_08005068(struct O5068 *o, s32 *p)
{
    volatile s32 d[3];
    volatile s32 v[3];
    volatile s32 *new_var;
    s32 vx, vy, vz, scale, dist;
    s32 angle;
    s32 x, y;

    d[0] = (x = (p[0] - o->x) << 8);
    d[1] = (y = (p[1] - o->y) << 8);
    d[2] = (p[2] - o->z) << 8;
    dist = abs(o->x - p[0]) + abs(o->y - p[1]) + abs(o->z - p[2]);
    new_var = &v[0];
    new_var[0] = sub_080193AC(x, dist);
    new_var[1] = (vy = sub_080193AC(y, dist));
    new_var[2] = (vz = sub_080193AC(d[2], dist));
    vx = v[0];
    scale = o->f74;
    o->f44 = (vx * scale) / 256;
    o->f48 = (vy * scale) / 128;
    o->f4C = (vz * scale) / 256;
    if ((vx != 0) || (vz != 0))
    {
        angle = 0x16000 - sub_0801934C(vx, vz);
        angle &= 0xFFFF;
        angle /= 0x4000;
        o->f13E = angle;
    }
}
