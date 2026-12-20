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

s32 sub_0801AF64(s32, s32);                         /* extern */

s32 sub_0801D74C(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        if ((sub_0801AF64(arg2, 0x0840A774) != 0) && (sub_0801AF64(arg2, 0x0840A76C) != 0)) {
            return 0;
        }
        M2C_FIELD(arg0, s32 *, 0x30) = arg1;
        M2C_FIELD(arg0, s32 *, 0x34) = arg2;
        goto block_5;
    }
block_5:
    return 0x0840A774;
}
