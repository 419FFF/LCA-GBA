#include "common.h"

extern u8 *sub_08003528(s32);
extern void sub_08004924(void *, void *);
extern u8 *D_03000A18;
extern u8 D_03006521;
void sub_08014C88(void)
{
  int new_var;
  u16 x = 0xFFC0;
  u16 i = 0;
  s32 n;
  u8 *obj;
  u8 zero;
  do
  {
    u8 *p;
    u8 f;
    u8 m;
    obj = sub_08003528(0);
    *((s32 *) (obj + 0x20)) = x + 0x78;
    *((s32 *) (obj + 0x24)) = 0x5C;
    obj[0x13E] = 3;
    sub_08004924(obj, (void *) 0x0801536D);
    p = D_03000A18 + 0x156;
    p += i;
    n = (*((s32 *) (obj + 0x70)) = (*p) - 0x30);
    if (n <= 4)
    {
      if (n < 0)
      {
        n = 0;
      }
    }
    else
    {
      n = 4;
    }
    *((s32 *) (obj + 0x70)) = n;
    f = (obj[0x138] = obj[new_var = 0x138]);
    m = 4;
    zero = 0;
    obj[0x138] = m | obj[0x138];
    x += 0x20;
    i++;
  }
  while (i <= 4);
  D_03006521 = zero;
}
