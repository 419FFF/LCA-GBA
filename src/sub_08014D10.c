#include "common.h"

typedef struct Obj
{
  u8 pad0[0x20];
  s32 x20;
  s32 x24;
  u8 pad28[0x102 - 0x28];
  u16 x102;
  u8 pad104[0x128 - 0x104];
  u8 x128;
  u8 pad129[3];
  u8 x12C;
  u8 pad12D[0x138 - 0x12D];
  u8 x138;
} Obj;
extern s32 sub_08000DC8(void);
extern u32 sub_080195D0(u8, u8);
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, s32, s32);
extern void sub_08004924(Obj *, void (*)(void));
extern void sub_08015350(void);
extern u32 sub_08019558(u32);
extern s32 D_0300651C;

void sub_08014D10(u32 arg)
{
    Obj *objs[5];
    u16 n = 0;
    s16 pos;
    Obj *o;

    D_0300651C = sub_08019558(arg << 8) * 5;
    pos = 0x88 - D_0300651C / 16;
    if (D_0300651C < 0x80)
        pos -= 16;
    if (D_0300651C > 0x80)
    {
        u16 j;
        for (j = 0; D_0300651C > 0xFF; j++)
        {
            s32 r;
            u8 *p;
            o = sub_08003528(0);
            o->x20 = n * 32 + pos;
            o->x24 = 0x68;
            sub_0800431C(o, 0x1A4, 0x1E);
            r = sub_08000DC8();
            p = &o->x12C;
            o->x102 = sub_080195D0(r, *p) << 8;
            sub_08004924(o, sub_08015350);
            o->x128 = 0xC;
            o->x138 |= 4;
            D_0300651C -= 0x100;
            objs[n] = o;
            n++;
        }
        if (D_0300651C > 0x7F)
        {
            o = sub_08003528(0);
            o->x20 = n * 32 + pos;
            o->x24 = 0x68;
            sub_0800431C(o, 0x230, 0x1E);
            sub_08004924(o, sub_08015350);
            o->x128 = 0xC;
            o->x138 |= 4;
            objs[n] = o;
        }
    }
    else
    {
        o = sub_08003528(0);
        o->x20 = pos;
        o->x24 = 0x68;
        sub_0800431C(o, 0x230, 0x1E);
        sub_08004924(o, sub_08015350);
        o->x128 = 0xC;
        o->x138 |= 4;
        objs[0] = o;
    }
}
