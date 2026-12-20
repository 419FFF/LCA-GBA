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

void sub_08000954(void) {
    void *temp_r1;
    void *temp_r2;

    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x74) = 0;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x75) = 2;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x77) = 4;
    temp_r1 = *(void **)0x03000A18;
    M2C_FIELD(temp_r1, s32 *, 0x78) = 0x06000000;
    M2C_FIELD(temp_r1, s32 *, 0x7C) = 0x06001000;
    M2C_FIELD(temp_r1, s32 *, 0x84) = 0x06002000;
    M2C_FIELD(temp_r1, s8 *, 0xA8) = 0;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0xA9) = 2;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0xAB) = 5;
    temp_r2 = *(void **)0x03000A18;
    M2C_FIELD(temp_r2, s32 *, 0xAC) = 0x06000000;
    M2C_FIELD((temp_r2 + 0xAC), s32 *, 4) = 0x06001000;
    M2C_FIELD(temp_r2, s32 *, 0xB8) = 0x06002800;
    M2C_FIELD(temp_r2, s8 *, 0x16) = 0;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x17) = 1;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x18) = 0;
    M2C_FIELD(*(void **)0x03000A18, s8 *, 0x19) = 1;
}
