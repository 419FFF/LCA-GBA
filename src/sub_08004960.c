#include "common.h"

void sub_08004960(u8 *p) {
    u8 *flag = p + 0x12B;
    u32 old = *flag;
    if (old == 0) {
        u32 *prev = (u32 *)(p + 0xAC);
        *(u32 *)prev = *(u32 *)0x030032BC;
        *(u32 *)0x030032BC = (u32)p;
        *(u32 *)(p + 0xB0) = old;
        if (*(u32 *)prev != 0)
            *(u32 *)(*(u32 *)prev + 0xB0) = (u32)p;
        *(u8 *)(p + 0x13A) = old;
        *flag = 1;
        (*(u16 *)0x03003D1A)++;
    }
}
