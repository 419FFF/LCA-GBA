#include "common.h"

extern u8 *D_030032B0;
extern u32 D_030032B8;
void sub_080081D4(u8 *a) {
    register u8 *arg = a;
    register u8 *p = D_030032B0;
    while (p != 0) {
        if (D_030032B8 == *(u32 *)(p + 0xA8)) {
            u32 idx = arg[0] * 4;
            u8 *base = p + 0x78;
            u32 *value = (u32 *)(base + idx);
            *value += arg[1];
        }
        p = *(u8 **)(p + 0x98);
    }
}
