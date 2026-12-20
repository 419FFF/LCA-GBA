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

void sub_08008C34(u8 *arg0) {
    s32 temp_r2;
    s32 temp_r2_2;
    void *temp_r1;
    void *temp_r3;
    void *temp_r4;

    if (M2C_FIELD(*(void **)0x03000A18, u16 *, 0x34) == 0) {
        temp_r3 = *(void **)0x03000A1C;
        temp_r4 = *(void **)0x030032B8;
        temp_r1 = M2C_FIELD(temp_r4, void **, 0xC4);
        temp_r2 = M2C_FIELD(temp_r3, s32 *, 0x20);
        if ((temp_r2 > (s32) M2C_FIELD(temp_r1, s32 *, 0)) && (temp_r2 < (s32) M2C_FIELD(temp_r1, s32 *, 8))) {
            temp_r2_2 = M2C_FIELD(temp_r3, s32 *, 0x28);
            if ((temp_r2_2 > (s32) M2C_FIELD(temp_r1, s32 *, 4)) && (temp_r2_2 < (s32) M2C_FIELD(temp_r1, s32 *, 0xC))) {
                sub_080116A4(temp_r4 + 0xE4, *arg0);
            }
        }
    }
}
