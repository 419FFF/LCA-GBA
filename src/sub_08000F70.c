#include "common.h"

extern u8 D_03005EE0;
extern u8 *D_03003D3C;
extern u16 *D_03000A18;
void sub_08000F70(void){
    if (D_03005EE0 == 0) {
        u8 *p = D_03003D3C;
        u32 r = p[0x18] >> 3;
        u32 g = p[0x19] >> 3;
        u32 b = p[0x1a] >> 3;
        u16 t = *D_03000A18;
        u32 f = 16 - t;
        u32 x = (r*f<<12)>>16;
        u32 y = (g*f<<12)>>16;
        u32 z = (f*b<<12)>>16;
        *(vu16*)0x05000000 = x | ((z<<10) | (y<<5));
    }
}
