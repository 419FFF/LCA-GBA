#include "common.h"

extern u8 *D_030032B8;
void sub_08008594(u8 *arg0) {
    register u32 saved;
    u8 value;
    saved = (u32)D_030032B8;
    value = arg0[0];
    *(u8 *)(saved + 0x125) = value;
    if (arg0[0] & 8)
        *(u8 *)(saved + 0x139) = 0;
}
void sub_08008564(u8 *arg0) {
    register u32 saved;
    u8 value;
    saved = (u32)D_030032B8;
    value = arg0[1];
    *(u16 *)(saved + 0x11A) = value;
    value = arg0[0];
    *(u8 *)(saved + 0x123) = value;
}
