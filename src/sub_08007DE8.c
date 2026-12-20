#include "common.h"

extern u8 *D_030032B8; extern u32 *D_030001C4;
extern void sub_080116A4(void *, u32);
extern void sub_080114AC(void *, u32);
extern u32 sub_08000DC8(void);
void sub_08007D78(u8 *a) { u8 *base=D_030032B8; sub_080116A4(base+0xE4, base[0x78 + a[0]*4]); }
void sub_08007D9C(u8 *a) { u32 x=a[1]<<8; u32 y=(sub_08000DC8()+1)*x; sub_080116A4(D_030032B8+0xE4, (y>>16)+a[0]); }
void sub_08007DE8(void) { sub_080114AC(D_030032B8+0xE4,0); }
void sub_08007E44(u8 *a) { if (D_030001C4[a[0]] == a[1]) sub_080116A4(D_030032B8+0xE4,a[2]); }
