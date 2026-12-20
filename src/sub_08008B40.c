#include "common.h"

extern u8 *D_030032B8;
extern u16 *D_03000A18;

void sub_08008B40(void) {
    if (*(u32 *)(D_030032B8 + 0x64) & 0x10) {
        u16 *p = D_03000A18;
        u16 z = 0;
        u16 v = 0x800;
        p[0x18] = v;
        p[0x19] = z;
    }
}
