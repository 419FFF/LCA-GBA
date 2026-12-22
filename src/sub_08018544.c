#include "common.h"

extern u32 D_030047DC[];
extern u8 D_0300480C[];
extern u8 D_03004D8C[];
void sub_08018544(void)
{
  u32 *s;
  *(vu32 *)0x040000C4 = 0x08440004;
  *(vu16 *)0x040000C6 = 0x440;
  s = D_030047DC;
  if (s[0] & 2)
  {
    *(vu32 *)0x040000BC = (u32)D_03004D8C;
    s[3] = (u32)D_0300480C;
  }
  else
  {
    *(vu32 *)0x040000BC = (u32)D_0300480C;
    s[3] = (u32)D_03004D8C;
  }
  *(vu16 *)0x040000C6 = 0xB640 | 0x20;
  *s ^= 2;
}
