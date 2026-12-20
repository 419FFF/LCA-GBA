#include "common.h"

extern u8 *D_030032B8;
extern void sub_080116A4(void *, u32);
void sub_08008E14(u8 *a) {
    u8 *b = a;
    u8 *p = D_030032B8;
    if (p[0x12F] != 0) {
        sub_080116A4(p + 0xE4, a[0]);
    } else if (p[0x131] != 0) {
        sub_080116A4(p + 0xE4, a[0]);
    } else if (p[0x124] != 0) {
        sub_080116A4(p + 0xE4, b[0]);
    }
}
