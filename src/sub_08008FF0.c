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

M2C_UNK sub_080006FC(s32, u8, u8, s32, s32);        /* extern */
M2C_UNK sub_0801AF24(s32, void *);                  /* extern */

void sub_08008FF0(void *arg0) {
    sub_0801AF24(0x030005CC, arg0);
    sub_080006FC(0x030005CC, M2C_FIELD(arg0, u8 *, 0x20), M2C_FIELD(arg0, u8 *, 0x21), 0xE, 0);
}
