#include "common.h"

void sub_08008110(void *arg0)
{
  s32 new_var2;
  s32 *temp_r1_2;
  int new_var;
  s32 temp_r1;
  new_var2 = *((s32 *) (((s8 *) (*((void **) 0x030032B8))) + 0xA8));
  temp_r1 = new_var2;
  if (temp_r1 != 0)
  {
    new_var = (*((u8 *) (((s8 *) arg0) + 0))) * 4;
    temp_r1 = temp_r1 + 0x78;
    temp_r1_2 = temp_r1 + new_var;
    *temp_r1_2 += *((u8 *) (((s8 *) arg0) + 1));
  }
}
