#include "common.h"

struct S { u32 f0; u8 p0[4]; u32 f8; u8 p1[4]; s32 f10; u8 p2[8]; u32 f1C; u8 p3[4]; s32 f24; u8 p4[4]; s32 f2C; s32 f30; s32 f34; u32 f38; s32 f3C; u8 p5[0x18]; u32 f58; u8 p6[0xC]; u32 f68; u8 p7[0xC]; s32 f78; };
struct A { u8 p[4]; s32 f4; u8 q[0xC]; s32 f14; };
struct B { u8 p[0x3C]; u32 f3C; };
extern struct A D_030047DC;
extern struct B D_03005BC4;
extern u16 D_08033E4C[];
extern u32 D_0803924C[];
extern s32 sub_08019358(s32, s32);
void sub_08019178(struct S *s)
{
  u32 b;
  u32 a;
  u32 flags = s->f0;
  if (flags & 1)
    return;
  if (flags & 8)
  {
    u32 v;
    b = ((s->f2C + s->f24) << 7) + s->f30 + s->f34;
    if (b <= 0x29FF)
      v = D_08033E4C[b];
    else
      v = D_0803924C[b - 0x2A00];
    s->f10 = sub_08019358(v << 12, D_030047DC.f4) * 16;
  }
  if (flags & 0x10)
  {
    a = s->f68;
    b = (s->f38 * D_03005BC4.f3C) >> 8;
    if (D_030047DC.f14 != 0)
    {
      s32 pan = s->f3C;
      s32 e = s->f78 - 0x20;
      pan += (u32)((pan > 0x3F ? 0x80 - pan : pan + 0x80) * e) >> 5;
      if (pan < -0x40)
        pan = -0x40;
      else if (pan > 0x40)
      {
        if (flags || b)
          pan = 0x40;
        else
          pan = 0x40;
      }
      if (flags & 4)
      {
        u32 c = s->f58 >> 4;
        s->f8 = ((0x40 - pan) * b * a * c) >> 24;
        s->f1C = ((pan + 0x40) * b * a * c) >> 24;
      }
      else
      {
        s->f8 = ((0x40 - pan) * b * a) >> 12;
        s->f1C = ((pan + 0x40) * b * a) >> 12;
      }
    }
    else if (flags & 4)
      s->f8 = (b * a * s->f58) >> 22;
    else
      s->f8 = (b * a) >> 6;
  }
  s->f0 = flags & ~0x18;
}
