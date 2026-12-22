#include "common.h"

extern volatile u32 D_030047DC[];
extern volatile u32 D_03005D84;
extern void sub_0801804C(void);
extern void sub_080176F0(void);
inline static u32 SetAudioCount(u32 x, volatile u32 *p)
{
  u32 n;
  u32 max;
  u32 total;
  n = p[11];
  max = 18 - n;
  if (x > max)
    x = max;
  p[10] = x;
  total = n + x;
  p[2] = total;
  return total;
}

void sub_08018274(u32 a, u32 b)
{
  D_030047DC[10] = a;
  D_03005D84 = b;
  b = a;
  if (b > 18)
  {
    if (a)
    {
      b = 18;
    }
    else
    {
      b = 18;
    }
  }
  if (!SetAudioCount(b, D_030047DC))
  {
    sub_0801804C();
  }
  if (a && (!(D_030047DC[0] & 1)))
  {
    sub_080176F0();
  }
}
