#include "common.h"

struct A { u8 pad[0x40]; u8 *p; };
struct B { u8 pad[0x2C]; u32 v; };
extern struct A D_03005BC4;
extern struct B D_030047DC;
u32 sub_080181FC(u32 index)
{
  u8 *p = D_03005BC4.p;
  u32 r;
  if (p == 0)
    r = D_030047DC.v;
  else
    r = p[((u32 *)(p + 4))[index]];
  return r;
}
