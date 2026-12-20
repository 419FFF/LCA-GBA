#include "common.h"

extern s32 *D_030032B8;
extern void sub_080116A4(void *, u32);
void sub_08008BB4(u8 *a)
{
  s32 *obj = D_030032B8;
  u8 *new_var;
  s32 *b = *((s32 **) (((u8 *) obj) + 0xC4));
  s32 x = obj[0x20 / 4];
  if (x <= b[0])
  {
    return;
  }
  if (x >= b[2])
  {
    return;
  }
  ;
  if (obj[0x28 / 4] <= b[1])
  {
    return;
  }
  if (obj[0x28 / 4] >= b[3])
  {
    return;
  }
  new_var = (u8 *) obj;
  sub_080116A4(new_var + 0xE4, a[0]);
}
