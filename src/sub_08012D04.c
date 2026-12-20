#include "common.h"

typedef struct { u8 pad[8]; u32 f8; u32 fC; } Q;
extern u8 *D_03000A18;
extern u8 D_03005F8C, D_03004110, D_03004348, D_03004349;
extern u32 D_03005F78[];
extern u32 *D_0300410C;
extern void sub_0801AE94(void *, s32, s32);
void sub_08012D04(void) {
    if (D_03000A18[0x1A] == 5) D_03000A18[0xE8] = 1;
    else D_03000A18[0x1A] = 0;
    D_03005F8C = 1;
    D_03000A18[0x1B] = 0;
    D_0300410C = D_03005F78;
    D_03004110 = 0;
}
extern Q *D_03000A18q;
void sub_08016328(void) {
    sub_0801AE94(D_03000A18 + 0xDC, 0, 0x44);
    D_03004349 = 0;
    D_03004348 = 0;
    ((Q *)D_03000A18)->f8 = 0;
    D_03005F8C = 1;
    D_03000A18[0x25] = 1;
    D_03000A18[0x26] = 1;
    ((Q *)D_03000A18)->fC = 0;
    D_03004110 = 0;
}
