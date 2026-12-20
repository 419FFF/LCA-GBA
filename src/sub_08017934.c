#include "common.h"

typedef struct { u32 a; u8 p[0x24]; u32 f28; u32 cnt; } S1;
typedef struct { u32 first; u32 rest[0x1E]; } E;
typedef struct { u32 a; u8 p[0x1C]; u32 b; u8 p2[0x14]; u32 d; u32 e; u8 q[8]; u32 f; } S2;
extern S1 D_030047DC;
extern E D_0300530C[];
extern S2 D_03005BC4;
extern u32 D_03005DDC;
extern void sub_08017388(int);
extern void sub_08019374(u32, u32);
extern void sub_08018800(void);
void sub_08017934(void)
{
    u32 i;
    for (i = 0; i < D_030047DC.cnt; i++)
        D_0300530C[i].first = 1;
    if (D_030047DC.f28 == 0) {
        vu32 *dma;
        *(vu16 *)0x04000084 = 0;
        D_030047DC.a = 0;
        dma = (vu32 *)0x040000D4;
        dma[0] = (u32)sub_08018800;
        dma[1] = 0x03000000;
        dma[2] = 0x80000070;
        dma[2];
        *(vu32 *)0x04000100 = 0;
    }
    sub_08017388(0);
    D_03005BC4.a = 0;
    D_03005BC4.b = 0;
    if (D_03005BC4.d) {
        D_03005BC4.e = D_03005BC4.d >> 16;
        D_03005BC4.d = 0;
    }
    if (D_03005BC4.f) {
        sub_08019374(D_03005BC4.f, D_03005DDC);
        D_03005BC4.f = 0;
    }
}
