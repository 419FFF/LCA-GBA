#include "common.h"

extern u8 D_030005CC[];
extern u8 D_0801F594[];
extern u8 **D_030001C8;
extern void sub_0801AF24(void *, void *, u32);
extern void sub_080006FC(void *, u32, u32, u32, u32);

void sub_08009064(u8 *a) {
    sub_0801AF24(D_030005CC, D_0801F594, ((u32 *)D_030001C8)[a[0]]);
    sub_080006FC(D_030005CC, a[1], a[2], 14, 0);
}
