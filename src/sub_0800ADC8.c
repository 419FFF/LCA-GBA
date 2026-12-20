#include "common.h"

extern u32 *D_03003D3C;
extern u8 *D_03003D40;
s32 sub_0800ADC8(s32 a, s32 b)
{
  s32 c;
  s32 d;
  s32 e;
  s32 tmp;
  u8 t;
  tmp = a >> 8;
  tmp += 4;
  a = tmp >> 3;
  tmp = b >> 8;
  tmp += 4;
  b = tmp >> 3;
  c = (a + b) >> 1;
  d = a - b;
  tmp = D_03003D3C[1];
  e = c + (tmp * d);
  ;
  return (-(D_03003D40[e] & 0x7f)) << 11;
}
