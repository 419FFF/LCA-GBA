#include "common.h"

typedef struct { u8 p[4]; s32 f4; } In;
typedef struct { u8 p[0xC]; In *c; } Ou;
extern u8 D_030005CC[];
extern Ou *D_0300410C;
extern u8 D_08033CA0[], D_08033CA8[];
extern s32 sub_08000D58(s32);
extern void sub_0801AF24();
extern void sub_080006FC(void *, s32, s32, s32, s32);
void sub_08013EE4(void)
{
    s32 a, b, t;
    u8 *buf = D_030005CC;
    u8 *fmt = D_08033CA0;
    sub_0801AF24(buf, fmt, sub_08000D58(0x16));
    a = -1;
    b = 0;
    sub_080006FC(buf, a, 5, 14, b);
    t = D_0300410C->c->f4;
    sub_0801AF24(t, fmt, sub_08000D58(0x17));
    {
        s32 x = sub_08000D58(0x2E);
        sub_0801AF24(buf, D_08033CA8, 0x23, x, 0x24, sub_08000D58(0x2F));
    }
    sub_080006FC(buf, a, 14, 14, b);
}
