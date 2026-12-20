#include "common.h"

typedef struct { u32 f0; u8 pad[0x3C]; u8 *f40; u32 *f44; } B;
typedef struct { u8 pad[0x2C]; u32 f2C; } G;
extern B D_03005BC4;
extern G D_030047DC;
extern u32 D_0300530C[];
extern u32 D_03005DD8, D_03005DDC;
extern u32 *sub_08019374(u32, u32);
void sub_080180F4(u32 a) { u32 *b = (u32 *)&D_03005BC4; u32 o = 0x1BC; *(u32 *)((u8 *)b + o) = a; }
void sub_08018120(void) {
    if ((D_03005BC4.f0 & 3) == 2) {
        u32 i;
        u32 *p;
        D_03005BC4.f0 = (D_03005BC4.f0 & ~2) | 1;
        i = 0;
        if (i < D_030047DC.f2C) {
            p = D_0300530C;
            do {
                *p &= ~2;
                p += 31;
                i++;
            } while (i < D_030047DC.f2C);
        }
    }
}
void sub_08018098(u8 *a) {
    u32 *dst;
    u32 *src;
    u32 i;
    D_03005BC4.f40 = a;
    if (D_03005BC4.f44) sub_08019374((u32)D_03005BC4.f44, D_03005DDC);
    dst = sub_08019374(a[2] << 2, D_03005DD8);
    D_03005BC4.f44 = dst;
    src = (u32 *)(a + ((a[3] << 2) + 4));
    for (i = 0; i < a[2]; i++) {
        *dst++ = (u32)src;
        src = (u32 *)((u8 *)src + ((*src + 0x7F) >> 2 << 2));
    }
}
