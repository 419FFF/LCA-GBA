#include "common.h"

struct G
{
  u8 p[0x14];
  s32 a;
  u8 q[4];
  s8 *buf;
  u8 z[0xc];
  u32 n;
};
extern struct G D_030047DC;
extern s32 sub_08019358(s32, s32);
void sub_08017640(s32 arg)
{
  struct G *g = &D_030047DC;
  u32 size;
  u32 i;
  u32 lo;
  u32 hi;
  s32 x;
  s32 off;
  u32 count = g->n;
  size = 512;
  if (count > 2)
  {
    size = count << 8;
  }
  if (arg == 0)
  {
    arg = size >> 8;
    if ((&D_030047DC)->a)
    {
      arg = arg * 15;
    }
    else
    {
      arg = arg << 3;
    }
  }
  if ((&D_030047DC)->buf && size)
  {
    i = sub_08019358(size << 4, arg);
    lo = (size - i) >> 1;
    i += lo;
    hi = i;
    for (i = 0; i < size; i++)
    {
      if (i < lo)
      {
        (&D_030047DC)->buf[i] = -128;
      }
      else
      {
        {
          if (i >= hi)
          {
            (&D_030047DC)->buf[i] = 127;
          }
          else
          {
            (&D_030047DC)->buf[i] = sub_08019358((i - lo) << 8, hi - lo) - 128;
          }
        }
      }
    }

  }
}
