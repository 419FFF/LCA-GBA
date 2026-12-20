#include "common.h"

void sub_080012D0(void)
{
    u32 *ptr = *(u32 **)0x030001C8;
    ptr[2] = 0;
    ptr[3] = 0;
    ptr[8] = 0;
    ptr[9] = 0;
    ptr[4] = 0;
    ptr[5] = 0;
    ptr[6] = 0;
    ptr[7] = 0;
    if (*(volatile u16 *)0x030009D0 & 1)
        ptr[2] = 1;
    if (*(volatile u16 *)0x030009D0 & 2)
        (*(u32 **)0x030001C8)[3] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x200)
        (*(u32 **)0x030001C8)[8] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x100)
        (*(u32 **)0x030001C8)[9] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x40)
        (*(u32 **)0x030001C8)[4] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x80)
        (*(u32 **)0x030001C8)[5] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x20)
        (*(u32 **)0x030001C8)[6] = 1;
    if (*(volatile u16 *)0x030009D0 & 0x10)
        (*(u32 **)0x030001C8)[7] = 1;
}
