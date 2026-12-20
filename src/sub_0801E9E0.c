#include "common.h"

/* machine draft (m2c) for agbcc -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 sub_0801E9CC();                                 /* extern */
s32 *sub_0801EE08();                                /* extern */

s32 sub_0801E9E0(s32 arg0) {
    s32 *temp_r4;

    temp_r4 = sub_0801EE08();
    *temp_r4 = sub_0801E9CC();
    return arg0;
}
