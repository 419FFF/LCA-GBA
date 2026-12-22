#include "common.h"

extern u8 *D_030032B8;
void func_08008798(void)
{
    u8 *p = D_030032B8;
    u8 val = p[0x129];
    p[0x128] = val;
}
