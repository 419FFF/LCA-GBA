#include "common.h"

void sub_08009168(void)
{
    extern void sub_08019354(const void *, void *, u32);
    if (*(s8 *)(*(u32 *)0x03000A18 + 0x12C) == 2) {
        sub_08019354((void *)0x08026318, (void *)0x06004000, 0x28A0);
        sub_08019354((void *)0x0802B458, (void *)0x06000000, 0x400);
        sub_08019354((void *)0x08026118, (void *)0x05000000, 0x100);
    } else {
        sub_08019354((void *)0x08021058, (void *)0x06004000, 0x25E0);
        sub_08019354((void *)0x08025C18, (void *)0x06000000, 0x400);
        sub_08019354((void *)0x08020E58, (void *)0x05000000, 0x100);
    }
}
