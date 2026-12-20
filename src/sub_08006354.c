#include "common.h"

/* machine draft (m2c) for agbcc -mthumb-interwork -O2, tried by autopilot */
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

void sub_08006354(void *arg0) {
    s32 var_r0;
    s32 var_r1;

    var_r0 = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - M2C_FIELD(M2C_FIELD(arg0, void **, 0xA8), s32 *, 0x24)) >> 6;
    if (var_r0 < 0) {
        var_r0 = 0 - var_r0;
    }
    var_r1 = var_r0 + 0x100;
    if (var_r1 > 0x3FF) {
        var_r1 = 0x400;
    }
    M2C_FIELD(arg0, s16 *, 0x112) = (s16) var_r1;
}
