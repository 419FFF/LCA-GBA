#include "common.h"

struct O { u8 p0[0x64]; u32 f64; u8 p1[0xC0]; u8 f128; u8 p2[0x14]; u8 f13D; };
struct D { u8 p0[0xE4]; u8 fE4; };
extern struct D *D_030032B8;
extern s32 sub_0800493C(struct D *, s32);
extern void sub_080115E8(void *, s32);
void sub_0800D2B0(struct O *o)
{
  u8 k = o->f13D;
  struct D *saved = D_030032B8;
  D_030032B8 = (struct D *)o;
  o->f64 &= ~2;
  switch (k)
  {
  case 0:
    sub_080115E8(&D_030032B8->fE4, sub_0800493C(D_030032B8, 1));
    break;
  case 1:
    sub_080115E8(&D_030032B8->fE4, sub_0800493C(D_030032B8, 3));
    break;
  case 2:
    sub_080115E8(&D_030032B8->fE4, sub_0800493C(D_030032B8, 2));
    break;
  case 3:
    sub_080115E8(&D_030032B8->fE4, sub_0800493C(D_030032B8, 0));
    break;
  case 4:
    sub_080115E8(&D_030032B8->fE4, sub_0800493C(D_030032B8, 4));
    break;
  }
  o->f128 = 0;
  D_030032B8 = saved;
}
