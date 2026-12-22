#include "common.h"

struct P { u8 pad[0x68]; u32 f68; u8 pad2[0x112 - 0x6C]; s16 f112; u8 pad3[0x133 - 0x114]; u8 f133; };
struct Q { u8 pad[0x64]; u32 f64; };
struct O { u8 p0[0xC]; s32 fC; s32 f10; u8 p5[0x20 - 0x14]; s32 f20; s32 f24; u8 p1[0x70 - 0x28]; s32 f70; u8 p2[0xD0 - 0x74]; s32 fD0; u8 p3[0x110 - 0xD4]; s16 f110; u8 p4[0x127 - 0x112]; u8 f127; u8 f128; };
extern struct P *D_030032B8;
extern struct Q *D_03000A1C[];
extern struct { s16 a; s16 b; } D_03004334;
extern struct O *D_030032D0;
extern void sub_0800431C(void *, s32, s32);
extern u16 sub_0801934C(s16, s16);
extern u16 sub_08019364(s32);
extern s32 sub_080193AC(s32, s32);
void sub_0800C064(struct O *o)
{
  s32 dx, dy;
  u16 d;
  s32 a, b;
  s32 t;
  if (o->f127 != 0)
  {
    sub_0800431C(o, 0x24D, 0);
    o->f70 = o->fD0;
    o->f128 = 0xC;
    D_030032B8->f133 = 1;
    D_030032B8->f112 = 0x100;
    D_030032B8->f68 |= 0x300;
    o->f20 = 0xDE;
    o->f24 = 0x9A;
  }
  if (D_03000A1C[D_03004334.b]->f64 & 0x100)
    o->fD0 = 0;
  else
    o->fD0 = o->f70;
  dx = o->fC - D_030032D0->fC;
  dy = o->f10 - D_030032D0->f10;
  d = sub_08019364(dx * dx + dy * dy);
  a = sub_080193AC(dx << 8, d);
  b = sub_080193AC(dy << 8, d);
  t = sub_0801934C(a, b) + 0x4000;
  t /= 256;
  t &= 0xFF;
  o->f110 = t;
}
