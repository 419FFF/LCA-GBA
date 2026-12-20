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

M2C_UNK sub_080116A4(void *, u8);                   /* extern */

void sub_08008EB8(u8 *arg0) {
    void *temp_r2;

    temp_r2 = *(void **)0x030032B8;
    if (M2C_FIELD(temp_r2, s32 *, 0x64) & 0x20000) {
        M2C_FIELD(temp_r2, s32 *, 0x4C) = 0;
        M2C_FIELD(temp_r2, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r2, s32 *, 0x44) = 0;
        M2C_FIELD(temp_r2, s32 *, 0x34) = 0;
        M2C_FIELD(temp_r2, s32 *, 0x30) = 0;
        M2C_FIELD(temp_r2, s32 *, 0x2C) = 0;
        sub_080116A4(temp_r2 + 0xE4, *arg0);
    }
}
