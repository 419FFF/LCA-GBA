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
void *sub_08003528(s32);
s32 sub_0800493C(void *, s32);
M2C_UNK sub_080115E8(void *, s32);
void sub_080089B0(void *arg0)
{
  unsigned short temp_r5;
  void *temp_r0;
  void *temp_r7;
  temp_r5 = ((*((u8 *) (((s8 *) arg0) + 3))) << 8) | (*((u8 *) (((s8 *) arg0) - -0)));
  temp_r7 = *((void **) 0x030032B8);
  temp_r0 = sub_08003528(0);
  *((void **) 0x030032B8) = temp_r0;
  *((s32 *) (((s8 *) temp_r0) + 0x20)) = (s32) (*((u8 *) (((s8 *) arg0) + 1)));
  *((s32 *) (((s8 *) temp_r0) + 0x24)) = (s32) (*((u8 *) (((s8 *) arg0) + 2)));
  if (temp_r5 != 0)
  {
    sub_080115E8(temp_r0 + 0xE4, sub_0800493C(temp_r0, temp_r5));
  }
  *((s8 *) (((s8 *) (*((void **) 0x030032B8))) + 0x138)) = 4;
  *((s8 *) (((s8 *) (*((void **) 0x030032B8))) + 0x122)) = 1;
  *((void **) 0x030032B8) = temp_r7;
}
