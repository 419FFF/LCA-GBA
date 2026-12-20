#include "common.h"

/* identical to sub_0801ED54 (matched), with its names changed by decompdecomp */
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

s32 sub_0801EA30(s32, s32, s32);                    /* extern */

s32 sub_0801EE98(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_r0;
    s32 temp_r0_2;

    *(s32 *)0x030001C0 = 0;
    temp_r0 = sub_0801EA30(arg1, arg2, arg3);
    if (temp_r0 == -1) {
        temp_r0_2 = *(s32 *)0x030001C0;
        if (temp_r0_2 != 0) {
            *arg0 = temp_r0_2;
        }
    }
    return temp_r0;
}
