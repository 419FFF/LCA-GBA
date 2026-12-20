#include "common.h"

extern volatile u16 D_04000084;
extern volatile u32 D_030047DC;
extern void sub_08018800(void);
extern volatile u32 D_04000100;
void sub_0801804C(void) {
    vu16 *p = &D_04000084;
    *p = 0;
    D_030047DC = 0;
    p = (vu16 *)((u8 *)p + 0x50);
    *(vu32 *)p = (u32)sub_08018800 + 1;
    *((vu32 *)p + 1) = 0x03000000;
    *((vu32 *)p + 2) = 0x80000070;
    *((vu32 *)p + 2);
    D_04000100 = 0;
}
