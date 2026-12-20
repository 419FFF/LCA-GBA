#include "common.h"

extern u8 *D_030032B0;
void sub_08008298(u8 *a) {
    register u8 *p = D_030032B0;
    register u8 *arg = a;
    while (p != 0) {
        if (*(u16 *)(p + 0x106) == arg[0]) {
            u32 index = (u32)arg[1] << 2;
            u8 *base = p + 0x78;
            u32 *value = (u32 *)(base + index);
            *value += arg[2];
        }
        p = *(u8 **)(p + 0x98);
    }
}
