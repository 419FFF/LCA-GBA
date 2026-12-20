#include "common.h"

/* identical to sub_08012D78 (matched), with its names changed by decompdecomp */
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
void sub_08013E9C(void)
{
  s32 *var_r1;
  s32 *var_r2;
  s32 var_r0;
  void *temp_r1;
  void *temp_r2;
  temp_r2 = *((void **) 0x03000A18);
  *((u8 *) (((s8 *) temp_r2) + 0x10)) = (u8) ((*((u8 *) (((s8 *) temp_r2) + 0x10))) ^ 1);
  var_r1 = *((void **) 0x03000A18);
  temp_r1 = var_r1;
  if ((*((u8 *) (((s8 *) temp_r1) + 0x10))) != 0)
  {
    var_r2 = temp_r1 + 0x1A0;
    var_r1 = temp_r1 + 0x1A4;
    var_r0 = 0x08031460;
  }
  else
  {
    var_r2 = temp_r1 + 0x1A0;
    var_r1 = temp_r1 + 0x1A4;
    var_r0 = 0x08031458;
  }
  *var_r1 = var_r0;
  *var_r2 = var_r0;
}
