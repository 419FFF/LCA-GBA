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

M2C_UNK sub_080010F8();                             /* extern */
M2C_UNK sub_08002D08();                             /* extern */
M2C_UNK sub_0800A1BC();                             /* extern */

typedef struct { s32 x, y; } Position;

void sub_080011F4(void) {
    s32 offset, firstOffset;
    s32 *temp_r1_3;
    s32 *temp_r1_4;
    s32 *temp_r1_5;
    s32 *temp_r1_6;
    s32 *temp_r2_5;
    s32 *temp_r2_6;
    u8 temp_r2;
    u8 temp_r4;
    u8 temp_r7;
    void *temp_r0;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r2_2;
    void *temp_r2_3;
    void *temp_r2_4;
    void *temp_r3;
    void *temp_r4_2;

    temp_r1 = *(void **)0x03000A18;
    temp_r2 = M2C_FIELD(temp_r1, u8 *, 0x16);
    if (*(u8 *)0x030032AC != 0) {
        M2C_FIELD(temp_r1, u8 *, 0x16) = (u8) M2C_FIELD(temp_r1, u8 *, 0x17);
        M2C_FIELD(*(void **)0x03000A18, u8 *, 0x17) = temp_r2;
        temp_r2_2 = *(void **)0x03000A18;
        if (!(M2C_FIELD(temp_r2_2, s32 *, 0xC) & 0x10)) {
            temp_r7 = M2C_FIELD(temp_r2_2, u8 *, 0x22);
            if (temp_r7 == 0) {
                if ((u32) M2C_FIELD(temp_r2_2, u8 *, 0x15E) > 3U) {
                    temp_r4 = M2C_FIELD(temp_r2_2, u8 *, 0x18);
                    sub_080010F8();
                    temp_r1_2 = *(void **)0x03000A18;
                    M2C_FIELD(temp_r1_2, u8 *, 0x18) = (u8) M2C_FIELD(temp_r1_2, u8 *, 0x19);
                    M2C_FIELD(*(void **)0x03000A18, u8 *, 0x19) = temp_r4;
                    M2C_FIELD(*(void **)0x03000A18, u8 *, 0x15E) = temp_r7;
                    temp_r4_2 = *(void **)0x03000A18;
                    firstOffset = M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34;
                    temp_r3 = temp_r4_2 + 0x88;
                    temp_r2_3 = temp_r3 + firstOffset;
                    *(Position *)temp_r2_3 = M2C_FIELD(temp_r4_2, Position *, 0x38);
                    temp_r1_3 = temp_r3 + (M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34);
                    *temp_r1_3 -= 0x18;
                    offset = M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34;
                    temp_r2_4 = temp_r4_2 + 0x8C;
                    temp_r1_4 = temp_r2_4 + offset;
                    *temp_r1_4 -= 0x14;
                    temp_r1_5 = temp_r3 + (M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34);
                    *temp_r1_5 = (s32) *temp_r1_5 >> 4;
                    temp_r2_5 = temp_r2_4 + (M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34);
                    *temp_r2_5 = (s32) *temp_r2_5 >> 4;
                    temp_r2_6 = temp_r3 + (M2C_FIELD(temp_r4_2, u8 *, 0x19) * 0x34);
                    if ((s32) *temp_r2_6 < 0) {
                        *temp_r2_6 = 0;
                    }
                    temp_r0 = *(void **)0x03000A18;
                    offset = M2C_FIELD(temp_r0, u8 *, 0x19) * 0x34;
                    temp_r0 += 0x8C;
                    temp_r1_6 = temp_r0 + offset;
                    if ((s32) *temp_r1_6 < 0) {
                        *temp_r1_6 = 0;
                    }
                }
                sub_0800A1BC();
            }
        }
        sub_08002D08();
    }
}
