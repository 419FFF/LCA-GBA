#include "common.h"

typedef struct {
  u32 flags; u8 p4[0x20]; s32 f24; s32 f28; u8 p2C[8]; s32 f34; s32 f38; u8 p3C[4]; s32 f40; s32 f44; s32 f48; u8 pad[0x30];
} P;
typedef struct { u8 p0[0xC]; u32 fC; u32 f10; } Q;
typedef struct { u8 pad[0x2C]; s32 n; } A;
typedef struct { u8 pad[0x18]; s32 f18; } B;
extern A D_030047DC;
extern P D_0300530C[];
extern Q D_03005C18[];
extern B D_03005BC4;
extern void sub_08019178(void *);
extern void sub_0801929C(void *);
extern void sub_080192C8(void *);
extern s32 sub_0801935C(s32, s32);

void sub_08018A2C(void)
{
  s32 n = D_030047DC.n;
  P *p = D_0300530C;
  Q *q = D_03005C18;
  for (; n != 0; n--, p++, q++)
  {
    switch (q->fC)
    {
      case 0:
      {
        u32 v = q->f10;
        if (v != 0)
        {
          switch (sub_0801935C(D_03005BC4.f18, 3))
          {
            case 0:
              p->f24 = p->f28;
              break;
            case 1:
              p->f24 = p->f28 + (v >> 4);
              break;
            case 2:
              p->f24 = p->f28 + (v & 0xF);
              break;
          }
          p->flags |= 8;
        }
        break;
      }
      case 1:
        p->f34 += p->f44;
        p->flags |= 8;
        break;
      case 2:
        p->f34 -= p->f44;
        p->flags |= 8;
        break;
      case 5:
        p->f38 += p->f48;
        if (p->f38 < 0)
          p->f38 = 0;
        else if (p->f38 > 0x40)
          p->f38 = 0x40;
        p->flags |= 0x10;
      case 3:
      {
        u32 step = p->f44;
        if (step != 0)
        {
          u32 target = p->f40;
          s32 base = p->f28;
          if (target != base)
          {
            s32 cur;
            s32 diff = (target << 7) - ((base << 7) + (cur = p->f34));
            s32 sign = diff >> 31;
            if (((diff ^ sign) - sign) > step)
            {
              if (diff > 0)
                p->f34 = cur + step;
              else
                p->f34 = cur - step;
            }
            else
            {
              p->f34 = 0;
              p->f24 = target;
              p->f28 = target;
            }
            p->flags |= 8;
          }
        }
        break;
      }
      case 4:
        sub_0801929C(p);
        p->flags |= 8;
        break;
      case 6:
        sub_0801929C(p);
        p->f38 += p->f48;
        if (p->f38 < 0)
          p->f38 = 0;
        else if (p->f38 > 0x40)
          p->f38 = 0x40;
        p->flags |= 0x18;
        break;
      case 7:
        sub_080192C8(p);
        p->flags |= 0x10;
        break;
      case 10:
        p->f38 += p->f48;
        if (p->f38 < 0)
          p->f38 = 0;
        else if (p->f38 > 0x40)
          p->f38 = 0x40;
        p->flags |= 0x10;
        break;
    }
    sub_08019178(p);
  }
}
