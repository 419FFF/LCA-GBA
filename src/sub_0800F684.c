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

M2C_UNK sub_08003474(void *);                       /* extern */

void sub_0800F684(void *arg0) {
    s32 temp_r1;

    if (M2C_FIELD(arg0, u8 *, 0x127) != 0) {
        M2C_FIELD(arg0, s32 *, 0x20) = 0xF0;
        M2C_FIELD(arg0, s32 *, 0x24) = 0x20;
        M2C_FIELD(arg0, s32 *, 0x14) = 0xCC;
    }
    if (M2C_FIELD(*(void **)0x03000A18, s32 *, 0xC) & 0x10) {
        M2C_FIELD(arg0, s32 *, 0x20) = 0xF0;
        return;
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0xA8), s32 *, 0x64) & 0x200) {
        temp_r1 = M2C_FIELD(arg0, s32 *, 0x20);
        if (temp_r1 > (s32) M2C_FIELD(arg0, s32 *, 0x14)) {
            M2C_FIELD(arg0, s32 *, 0x20) = (s32) (temp_r1 - 1);
        }
    } else {
        sub_08003474(arg0);
    }
}
