#include "common.h"

struct O { u8 p0[0x20]; u32 a, b; u8 p1[0x28]; u32 d; u8 p2[0x1c]; u32 c; u8 p3[0x8c]; u16 e; u8 p4[0x26]; u8 f; u8 p5[0xf]; u8 g; };
extern struct O *sub_08003528(int);
extern u8 sub_08000DC8(void);
extern void sub_08004924(void *, void *);
extern void sub_0800431C(void *, int, int);
extern void sub_0800BC3C(void);
extern struct O *D_03003E28[];

void sub_0800BD48(void)
{
    u16 i;
    u16 v = 8;
    u32 k = 0x80;
    for (i = 0; i <= 6; i++) {
        struct O *o = sub_08003528(0);
        o->a = v;
        o->b = k;
        o->f = 0x0C;
        o->c = i;
        o->g = 4;
        o->d = 0;
        o->e = sub_08000DC8();
        sub_08004924(o, sub_0800BC3C);
        sub_0800431C(o, 0xBF, 0x1E);
        D_03003E28[i] = o;
        v += 0x20;
    }
}
