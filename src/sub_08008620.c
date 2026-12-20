#include "common.h"

void sub_08008590(void) {}

extern u8 *D_030032B8;
void sub_08008594(u8 *arg0) {
    u8 *base = D_030032B8;
    base[0x125] = arg0[0];
    if (arg0[0] & 8)
        base[0x139] = 0;
}
void sub_08008564(u8 *arg0) {
    u8 *base = D_030032B8;
    *(u16 *)(base + 0x11A) = arg0[1];
    base[0x123] = arg0[0];
}
void sub_08008620(void) {
    u32 *ptr = (u32 *)(D_030032B8 + 0xD0);
    if (*ptr != 0)
        *ptr = 0;
}
