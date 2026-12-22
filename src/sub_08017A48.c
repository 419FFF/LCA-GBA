#include "common.h"

struct R { s16 step; s16 limit; };
struct S { u32 f0; u8 p0[0x18 - 4]; u32 f18; u32 f1C; u32 f20; u32 f24; u8 p1[0x38 - 0x28]; union { s32 w; struct R r; } f38; s32 f3C; };
struct A { u8 p[0x10]; u32 f10; u8 q[0x28 - 0x14]; s32 f28; s32 f2C; };
struct T { u32 f0; u8 pad[0x78]; };
extern struct S D_03005BC4;
extern struct A D_030047DC;
extern struct T D_0300530C[];
extern void sub_080179CC(void);
extern void sub_08018864(void);
extern void sub_08018A2C(void);
extern void sub_08018BD4(void);
void sub_08017A48(void)
{
  struct S *new_var;
  u32 n;
  if (D_03005BC4.f0 & 4) return;
  D_03005BC4.f0 |= 4;
  if ((D_03005BC4.f0 & 3) == 1)
  {
    n = D_030047DC.f10;
    if (n != 0)
    {
      struct S *s = &D_03005BC4;
      do
      {
        u32 c;
        if (s->f20 == 0)
        {
          u32 z;
          sub_08018BD4();
          z = s->f18;
          if (z == 0)
          {
            struct R r = s->f38.r;
            s32 d = s->f38.r.step;
            if (d != 0)
            {
              s32 k = s->f3C + d;
              struct T *tp = D_0300530C;
              new_var = s;
              if ((d > 0) && (k >= r.limit))
              {
                new_var->f3C = r.limit;
                new_var->f38.w = z;
                goto fl;
              }
              if (k > 0)
              {
                s->f3C = k;
                fl:
                k = D_030047DC.f2C;
                if (k != 0)
                {
                  do
                  {
                    if (!(tp->f0 & 1)) tp->f0 |= 0x10;
                    k--;
                    tp++;
                  }
                  while (k != 0);
                }
              }
              else
              {
                goto bad;
              }
            }
            sub_08018864();
          }
          else
          {
            sub_08018A2C();
          }
          D_03005BC4.f18++;
          c = D_03005BC4.f18;
          if (c >= D_03005BC4.f24) D_03005BC4.f18 = 0;
          D_03005BC4.f20 = D_03005BC4.f1C;
        }
        {
          u32 m = D_03005BC4.f20;
          if (m > n) m = n;
          n -= m;
          D_03005BC4.f20 -= m;
          ((void (*)(u32))0x03000001)(m);
        }
      }
      while (n != 0);
    }
    goto end;
    bad:
    sub_080179CC();
    D_03005BC4.f3C = D_03005BC4.f38.r.limit;
    D_03005BC4.f38.w = 0;
  }
  else if (D_030047DC.f28 != 0)
  {
    ((void (*)(u32))0x03000001)(D_030047DC.f10);
  }
  end:
  D_03005BC4.f0 &= ~4;
}
