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

void sub_0800AB98(u32 arg0) {
    u32 temp_r0;
    u32 temp_r0_2;

    temp_r0 = *(u32 *)0x03003E24;
    if (temp_r0 != 0) {
        temp_r0_2 = temp_r0 + 1;
        *(u32 *)0x03003E24 = temp_r0_2;
        if (temp_r0_2 >= arg0) {
            *(u32 *)0x03003E24 = 0;
            M2C_FIELD(*(void **)0x03000A18, s8 *, 0x23) = 0;
        }
    }
}
