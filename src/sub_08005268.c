#include "common.h"

extern int abs(int);
typedef struct { u8 pad0[0x20]; s32 pos[3]; s32 vel[3]; u8 pad1[0x64 - 0x38]; u32 flags; u8 pad2[0x74 - 0x68]; s32 speed; u8 pad3[0x13E - 0x78]; u8 dir; } Obj;
u16 sub_0801934C(s16, s16);
s32 sub_080193AC(s32, s32);
void sub_08005268(Obj *a, s32 *t)
{
    s32 df[3];
    s32 d[3];
    s32 x, y, z;
    s32 sum;
    s32 dx;
    int new_var2;
    s32 *new_var;
    s32 dy;
    s32 d1;
    dx = (df[0] = (t[0] - a->pos[0]) << 8);
    dy = (df[1] = (t[1] - a->pos[1]) << 8);
    new_var = t;
    df[2] = (new_var[2] - a->pos[2]) << 8;
    sum = abs(a->pos[0] - t[0]) + abs(a->pos[1] - t[1]) + abs(a->pos[2] - t[2]);
    new_var2 = sum;
    if (new_var2 != 0)
    {
        s32 *out = d;
        out[0] = sub_080193AC(dx, new_var2);
        d1 = sub_080193AC(dy, new_var2);
        out[1] = d1;
        do {
            out[2] = sub_080193AC(df[2], new_var2);
        } while (0);
        if (!(a->flags & 0x20000))
        {
            a->vel[0] = (d[0] * a->speed) / 256;
            a->vel[1] = (d1 * a->speed) / 256;
            a->vel[2] = (d[2] * a->speed) / 256;
        }
        {
            s32 *v = d;
            if (v[0] != 0 || v[2] != 0)
            {
                s32 angle = (0x16000 - sub_0801934C(v[0], v[2])) & 0xFFFF;
                angle /= 0x4000;
                a->dir = angle;
            }
        }
    }
    else
    {
        a->vel[0] = new_var2;
        a->vel[1] = new_var2;
        a->vel[2] = new_var2;
    }
}
