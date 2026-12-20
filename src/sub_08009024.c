#include "common.h"

extern u8 D_030005CC[];
extern u8 D_0801F594[];
extern u8 **D_030001C4;
extern u8 *D_030032B8;
extern void sub_0801AF24(void *, void *, u32);
extern void sub_080006FC(void *, u32, u32, u32, u32);
extern void sub_080116A4(void *, u32);

void sub_080090A4(u8 *a) {
    sub_0801AF24(D_030005CC, D_0801F594, *(u32 *)(D_030032B8 + 0x78 + a[0] * 4));
    sub_080006FC(D_030005CC, a[1], a[2], 14, 0);
}
void sub_08009024(u8 *a) {
    sub_0801AF24(D_030005CC, D_0801F594, ((u32 *)D_030001C4)[a[0]]);
    sub_080006FC(D_030005CC, a[1], a[2], 14, 0);
}
void sub_08008E14(u8 *a) {
    u8 *p = D_030032B8;
    if (p[0x12F] || p[0x131] || p[0x124])
        sub_080116A4(p + 0xE4, a[0]);
}
