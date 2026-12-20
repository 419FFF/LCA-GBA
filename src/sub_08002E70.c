#include "common.h"

extern void sub_08000F70(void);
extern void sub_08000FC8(void);
void sub_08002E70(void) {
    sub_08000F70();
    if (*((u8 *)(*(u32 **)0x03000A18) + 0x1A) == 3)
        *(volatile u16 *)0x04000050 = 0xD7;
    else
        *(volatile u16 *)0x04000050 = 0xDF;
    *(volatile u16 *)0x04000054 = **(u16 **)0x03000A18;
    *(volatile u16 *)0x0400004C = 0;
    sub_08000FC8();
}
