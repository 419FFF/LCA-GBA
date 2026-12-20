#include "common.h"

typedef struct 
{
  s32 a;
  s32 b;
  s32 c;
} V3;
extern u8 *D_030032B0;
extern u8 *D_030032B8;
s32 sub_08003528(u8 *);
s32 sub_0800493C(s32, s32);
void sub_08004960(u8 *);
void sub_080115E8(s32, s32);
void sub_08006FE0(u8 *arg)
{
  u8 *p = D_030032B0;
  u8 *saved = D_030032B8;
  u32 high = arg[2] << 8;
  unsigned char new_var;
  u32 n = arg[1];
  n |= high;
  while (p != 0)
  {
    u8 **qp = (u8 **) (p + 0xB4);
    if ((*qp) == D_030032B8)
    {
      if (arg[0] == 1)
      {
        *((V3 *) p) = *((V3 *) ((*qp) + 0x20));
        *((V3 *) (p + 0x14)) = *((V3 *) p);
        *((V3 *) (p + 0x20)) = *((V3 *) (p + 0x14));
      }
      *qp = (u8 *) (*(p + 0x13A) = (new_var = 0));
      sub_08004960(p);
      if (n != new_var)
      {
        u8 *r = (u8 *) sub_08003528(p + 0x20);
        D_030032B8 = r;
        sub_080115E8((s32) (r + 0xE4), sub_0800493C((s32) r, n));
        D_030032B8 = saved;
      }
      p[0x127] = 1;
    }
    p = *((u8 **) (p + 0x98));
  }

}
