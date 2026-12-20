#include "common.h"

extern u8 *D_030032B8;
extern void sub_080116A4(void *, u32);

void sub_08008BF4(u8 *a) {
    s32 *r = *(s32 **)(D_030032B8 + 0xC4);
    s32 x = *(s32 *)(D_030032B8 + 0x20);
    s32 y;
    if (x < r[0] || x > r[2] || (y = *(s32 *)(D_030032B8 + 0x28), y < r[1]) || y > r[3]) {
        sub_080116A4(D_030032B8 + 0xE4, a[0]);
    }
}
