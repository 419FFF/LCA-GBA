#include "common.h"

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
void sub_08008138(void *arg0)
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
    *temp_r1_2 -= *((u8 *) (((s8 *) arg0) + 1));
  }
}
