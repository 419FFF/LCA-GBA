#include "common.h"

typedef struct { u8 p0[0xC]; u32 xC; u8 p10[0xB]; u8 x1B; u8 p1C[0x110]; s8 x12C; u8 p12D[0x37]; u16 *x164; u8 p168[0x10]; u8 *x178; } G;
extern G *D_03000A18;

void sub_08000644(u8 c, s16 x, s16 y, u8 pal) {
    u16 *dst = D_03000A18->x164;
    if (c == 0 || c == 0x20) {
        if ((D_03000A18->xC & 8) || D_03000A18->x1B != 0)
            return;
    }
    {
        s32 flag = 0;
        if (c == 0x10) c = 0x2F;
        if (c == 0xDF) c = 0x3F;
        if (c == 9) {
            c = 8;
            flag = 1;
        }
        if (D_03000A18->x12C == 3 || D_03000A18->x12C == 1) {
            if (c == 0x81) c = 0x0A;
            else if (c == 0x9F) c = 0x0B;
            else if (c == 0xBF) c = 0x09;
        }
        if (c > 0x9F)
            c = D_03000A18->x178[c - 0xA0];
        dst[x + (y << 5)] = c | (pal << 12) | (flag << 10);
    }
}
