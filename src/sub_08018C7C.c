#include "common.h"

void sub_08018C7C(u32 a)
{
  u32 *p = (u32 *) 0x03005BC4;
  p[3]++;
  if (p[3] > p[4]) p[3] = p[5];
  p[12] = a;
  p[11] = *(u8 *)(p[2] + p[3]);
  p[19] = ((u32 *)p[18])[p[11]];
}
