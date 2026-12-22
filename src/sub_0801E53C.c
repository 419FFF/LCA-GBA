#include "common.h"

union D_1E53C { double d; struct { s32 hi; u32 lo; } w; };
double sub_0801E53C(double x)
{
  union D_1E53C u, r;
  s32 e;
  u.d = x;
  e = (u.w.hi & 0x7ff00000) - 0x03400000;
  if (e > 0)
  {
    r.w.hi = e;
    r.w.lo = 0;
  }
  else
  {
    e = -e >> 20;
    if (e < 20)
    {
      r.w.hi = 0x80000 >> e;
      r.w.lo = 0;
    }
    else
    {
      r.w.hi = 0;
      e -= 20;
      r.w.lo = e < 31 ? 1 << (31 - e) : 1;
    }
  }
  return r.d;
}
