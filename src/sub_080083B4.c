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

M2C_UNK sub_08004924(void *, M2C_UNK *);            /* extern */
extern M2C_UNK sub_08005BB8;

void sub_080083B4(void) {
    void *temp_r0;
    void *temp_r2;

    temp_r0 = *(void **)0x030032B8;
    M2C_FIELD(temp_r0, s32 *, 0x34) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x2C) = 0;
    sub_08004924(temp_r0, &sub_08005BB8);
    temp_r2 = *(void **)0x030032B8;
    M2C_FIELD(temp_r2, s32 *, 0x64) = (s32) (M2C_FIELD(temp_r2, s32 *, 0x64) & 0xFFFDFFFF);
}
