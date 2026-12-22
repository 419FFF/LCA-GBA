#include "common.h"

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
#define DMA_SET(base, src, dst, cnt) { volatile u32 *d = (volatile u32 *)(base); d[0] = (u32)(src); d[1] = (u32)(dst); d[2] = (cnt); d[2]; }
typedef struct { u32 f0; s32 f4; u32 f8; u32 fC; u32 f10; u32 f14; } Snd;
extern Snd D_030047DC;
extern u32 D_0300480C[];
extern u32 D_03004D8C[];
extern u8 D_03004DAC[];
extern void sub_08019354(u32 *, void *, u32);
extern s32 sub_08019358(s32, s32);
extern void sub_08018658(void);
extern void sub_08018734(void);
void sub_080176F0(void)
{
    u32 a;
    u32 b;
    u8 i;
    u32 k, y;
    Snd *s = &D_030047DC;
    u32 t = s->f0 & 1;
    if (t != 0)
        return;
    a = t;
    sub_08019354(&a, D_0300480C, 0x05000160);
    b = t;
    sub_08019354(&b, D_03004D8C, 0x05000160);
    s->fC = (u32)D_0300480C;
    s->f0 = 1;
    { vu8 *r = (vu8 *)0x04000083; u32 x = 8; x |= *r; do { *r = x; } while (0); }
    for (i = 0; i <= 7; i++)
        REG32(0x040000A0) = D_03004D8C[i];

    DMA_SET(0x040000BC, D_03004DAC, 0x040000A0, 0xB6000004);
    REG32(0x04000100) = ((u16)(-sub_08019358(0x01000000, D_030047DC.f4))) | 0x800000;
    REG16(0x04000084) = 0x80;
    if (D_030047DC.f14 != 0)
    {
        { u32 x; k = 0x04000083; x = 0x80; y = *(u8 *)k; x |= y; *(u8 *)k = x; }
        for (k = 0; k <= 7; k = (u8)(k + 1))
        {
            vu32 *fifo = (vu32 *)0x040000A4;
            y = D_030047DC.f10;
            *fifo = *((u32 *)(((k * 4) + y) + (D_03004DAC - 0x20)));
        }
        DMA_SET(0x040000C8, D_030047DC.f10 + ((u32)D_03004DAC), 0x040000A4, 0xB6000004);
        REG16(0x04000082) = 0x9A00;
        DMA_SET(0x040000D4, sub_08018658, 0x03000000, 0x80000070);
    }
    else
    {
        REG16(0x04000082) = 0xB00;
        DMA_SET(0x040000D4, sub_08018734, 0x03000000, 0x80000070);
    }
}
