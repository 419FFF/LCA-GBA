#include "common.h"

void sub_08002E00(void)
{
  u8 *s = (u8 *) (*((u32 *) 0x03000A18));
  if (((*((u32 *) (s + 0x0C))) & 0x10) == 0)
  {
    u8 *p = (u8 *) (*((u32 *) 0x03003D3C));
    u32 r = p[0x18] >> 3;
    u32 g = p[0x19] >> 3;
    u32 b = p[0x1A] >> 3;
    if (s[0x23] == 0)
    {
      *((volatile u16 *) 0x05000000) = r | ((b << 10) | (g << 5));
    }
    *((volatile u16 *) 0x04000050) = 0x1242;
    *((volatile u16 *) 0x04000052) = 0x1003;
  }
  *((volatile u16 *) 0x0400004C) = 0;
  sub_08000FC8();
}
