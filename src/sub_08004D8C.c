#include "common.h"

struct Obj4D8C { u8 pad0[0x20]; s32 x; s32 y; s32 z; u8 pad2C[0x18]; s32 f44; s32 f48; s32 f4C; u8 pad50[0xEE]; s8 dir; };
extern u16 sub_0801934C(s16, s16);
extern u16 sub_08019364(s32);
extern s32 sub_080193AC(s32, u16);
extern void sub_08019558(u16, s32);

unsigned short sub_08004D8C(struct Obj4D8C *o, s32 *tgt)
{
    s32 d[3];
    s32 n[3];
    s32 *np;
    u16 len;
    s32 t;
    s32 angle;
    s32 k = 0x100;

    d[0] = tgt[0] - o->x;
    d[1] = tgt[1] - o->y;
    d[2] = tgt[2] - o->z;
    len = sub_08019364(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    np = n;
    n[0] = sub_080193AC(d[0] << 8, len);
    t = sub_080193AC(d[1] << 8, len);
    np[1] = t;
    np[2] = sub_080193AC(d[2] << 8, len);
    if (t != 0)
    {
        if (t > 0)
            o->f48 = k;
        else if (t < 0)
            o->f48 = -k;
    }
    angle = 0x16000 - sub_0801934C(n[0], n[2]);
    angle &= 0xFFFF;
    o->dir = angle / 0x4000;
    switch (o->dir)
    {
    case 0:
        if (n[2] != 0)
            o->f4C = k;
        break;
    case 1:
        if (n[0] != 0)
            o->f44 = k;
        break;
    case 2:
        if (n[2] != 0)
            o->f4C = -k;
        break;
    case 3:
        if (n[0] != 0)
            o->f44 = -k;
        break;
    }
    sub_08019558(len, k);
}
