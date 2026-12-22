#include "common.h"

struct G { u8 p[0x25]; s8 a; u8 b; };
extern u16 D_030009D0;
extern struct G *D_03000A18;
void sub_080137E0(void)
{
  if (D_030009D0 & 0x11)
    D_03000A18->a++;
  else if (D_030009D0 & 0x20)
    D_03000A18->a--;
  D_03000A18->a = D_03000A18->a > 2 ? 0 : (D_03000A18->a < 0 ? 2 : D_03000A18->a);
  switch (D_03000A18->a) {
    case 0: D_03000A18->b = 3; break;
    case 1: D_03000A18->b = 1; break;
    case 2: D_03000A18->b = 0; break;
  }
}
