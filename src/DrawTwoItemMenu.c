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
M2C_UNK sub_080006FC(s32, s32, s32, s32, s32);
s32 sub_08000D58(s32);
M2C_UNK sub_08012680(s32, u8, s32);
u8 sub_0801AF24(s32, s32, s32);
void DrawTwoItemMenu(void)
{
  s32 temp_r4;
  s32 temp_r4_2;
  u8 temp_r0;
  u8 temp_r0_2;
  u8 temp_r0_3;
  u8 var_r5;
  var_r5 = 0;
  temp_r4 = *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) 0x0300410C))) + 0xC)))) + 4));
  temp_r4_2 = 0U;
  temp_r0 = sub_0801AF24(temp_r4, 0x08033C54, sub_08000D58(0x23));
  if (((u32) temp_r0) > temp_r4_2)
  {
    var_r5 = temp_r0;
  }
  temp_r4_2 = *((s32 *) (((s8 *) (*((void **) (((s8 *) (*((void **) 0x0300410C))) + 0xC)))) + 0x18));
  temp_r0_2 = sub_0801AF24(temp_r4_2, 0x08033C54, sub_08000D58(0x22));
  if (((u32) temp_r0_2) > ((u32) var_r5))
  {
    var_r5 = temp_r0_2;
  }
  temp_r0_3 = sub_0801AF24(0x030005CC, 0x08033C54, sub_08000D58(0x59));
  if (((u32) temp_r0_3) > ((u32) var_r5))
  {
    var_r5 = temp_r0_3;
  }
  sub_08012680(6, var_r5, 5);
  sub_080006FC(0x030005CC, -1, 6, 0xE, 0);
}
