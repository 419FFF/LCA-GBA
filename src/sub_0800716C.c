#include "common.h"

struct Q
{
  u8 pad[0x1A0];
  s32 f1A0;
  s32 f1A4;
};
extern s32 *D_030001C8;
extern struct Q *D_03000A18;
extern u8 D_03003FC4[];
extern s32 sub_08000DC8();
void sub_0800716C(u8 *c)
{
  u32 r;
  u8 i;
  switch (c[0])
  {
    case 1:
      D_030001C8[1] = (4 * c[1]) * 150;
      break;

    case 13:
      { u32 random = (u32)sub_08000DC8() << 24;
      u32 mask = 0x07000000;
      mask &= random;
      r = mask >> 24; }
      for (i = 0; i <= 3; i++)
    {
      D_03003FC4[i] = r;
      D_03003FC4[i] &= 7;
      D_03003FC4[i + 4] = (r + 1) & 7;
      r = (r + 2) & 7;
    }

      if (D_030001C8[c[0]] == 0)
    {
      D_03000A18->f1A4 = D_03000A18->f1A0;
      D_03000A18->f1A0 = (s32) D_03003FC4;
    }
      D_030001C8[c[0]] = c[1] * 60;
      break;

    default:
      D_030001C8[c[0]] = c[1];
      break;

  }

}
