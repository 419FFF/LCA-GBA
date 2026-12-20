#include "common.h"

extern void sub_080116A4(void *, u32);
void sub_08008160(u8 *a) {
    u8 *arg = a;
    u8 *p = *(u8 **)0x030032B8;
    u8 *q = *(u8 **)(p + 0xA8);
    if (q) {
        u32 index = arg[0];
        index <<= 2;
        q += 0x78;
        q += index;
        if (*(u32 *)q == arg[1]) {
            u8 *dst = p;
            dst += 0xE4;
            sub_080116A4(dst, arg[2]);
        }
    }
}
