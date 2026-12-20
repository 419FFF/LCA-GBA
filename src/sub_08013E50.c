#include "common.h"

extern u8 *D_03000A18;
extern u8 D_03005F96;
void sub_08013E50(void) {
    u8 *p;
    u8 zero;
    p = D_03000A18;
    zero = 0;
    p[0x1A] = 3;
    D_03000A18[0x14] = zero;
    D_03005F96 = 1;
}
