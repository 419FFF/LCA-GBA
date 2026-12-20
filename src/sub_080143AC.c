#include "common.h"

struct S
{
  u8 p0[0x24];
  s32 f24;
  u8 p1[0x28];
  s32 f50;
  u8 p2[0x18];
  s32 f6C;
  s32 f70;
  u8 p3[0x88];
  u16 btn;
};
extern u8 D_030005CC[];
extern u8 D_08033CE8[];
extern u16 D_08033CB6[];
extern u8 *D_03000A18;
extern u8 D_0300434A;
extern s16 D_03004334[];
extern u32 D_030009D8;
extern s32 sub_08000D58(s32);
extern void sub_0800431C(struct S *, s32, s32);
extern void sub_0801835C(s32, s32, s32);
extern void sub_0801AF24(void *, void *, ...);
extern void sub_080006FC(void *, s32, s32, s32, s32);
inline u8 *inline_fn(int arg0, struct S *arg1)
{
  return (u8 *) ((D_03000A18 + arg0) + arg1->f50);
}

void sub_080143AC(struct S *s)
{
  int new_var;
  s32 moved = 0;
  s32 a;
  s32 new_var2;
  new_var = 1;
  switch (s->f70)
  {
    case 0:
      sub_0800431C(s, 1, 0x1E);
      a = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, a, s->f50 + 1, sub_08000D58(9));
      break;

    case 1:
      sub_0800431C(s, 0x14, 0x1E);
      a = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, a, s->f50 + 1, sub_08000D58(10));
      break;

    case 2:
      sub_0800431C(s, 0x51, 0x1E);
      a = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, a, s->f50 + 1, sub_08000D58(11));
      break;

    case 3:
      sub_0800431C(s, 0x6D, 0x1E);
      a = sub_08000D58(8);
      sub_0801AF24(D_030005CC, D_08033CE8, a, s->f50 + 1, sub_08000D58(12));
      break;

    case 4:
      sub_0800431C(s, 0x78, 0x1E);
      ;
      sub_0801AF24(D_030005CC, D_08033CE8, sub_08000D58(8), s->f50 + 1, sub_08000D58(13));
      break;

  }

  if (s->btn & 0x40)
  {
    s->f70++;
    if (s->f70 == 1)
    {
      s->f70 = 2;
    }
    if (s->f70 > 4)
    {
      s->f70 = 0;
    }
    moved = 1;
  }
  if (s->btn & 0x80)
  {
    s->f70--;
    if (s->f70 == 1)
    {
      s->f70--;
    }
    if (s->f70 < 0)
    {
      s->f70 = 4;
    }
    moved = 1;
  }
  if (moved)
  {
    sub_0801835C(D_08033CB6[s->f70], 0x3F, 0);
  }
  *inline_fn(0xDE, s) = s->f70;
  if (s->f50 == 0)
  {
    if (s->btn & 0x10)
    {
      D_0300434A++;
      if (D_0300434A == 8)
      {
        D_0300434A = 0;
      }
      sub_0801835C(0x1E, 0x3F, 0);
    }
    if (s->btn & 0x20)
    {
      D_0300434A--;
      if (D_0300434A == 0xFF)
      {
        D_0300434A = 7;
      }
      sub_0801835C(0x1E, 0x3F, 0);
    }
  }
  sub_080006FC(D_030005CC, -1, (s16) (((s->f24 / 8) + new_var) + s->f50), 0xF, 0);
  if (s->f50 == D_03004334[1])
  {
    if ((D_030009D8 & 3) == 0)
    {
      s->f6C = (s->f6C + 1) & 7;
    }
  }
  else
  {
    s->f6C = 4;
  }
  new_var2 = s->f6C;
  *(((u8 *) s) + 0x13E) = new_var2;
}
