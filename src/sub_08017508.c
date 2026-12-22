#include "common.h"

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
#define DMA_SET(base, src, dst, cnt) { volatile u32 *d = (volatile u32 *)(base); d[0] = (u32)(src); d[1] = (u32)(dst); d[2] = (cnt); d[2]; }
typedef struct { u32 flags; u8 p[0xC]; u32 off; void *ptr; u8 q[0xC]; void *fn; u8 r[4]; u32 n; } G;
typedef struct { u32 f0; u8 pad[0x78]; } Chan;
extern G D_030047DC;
extern void sub_08018544(void);
extern void sub_08018658(void);
extern void sub_08018734(void);
extern Chan D_0300530C[];
extern u8 D_03004DAC[];
extern u8 D_03005D8C[];
void sub_08017508(s32 a)
{
  u32 i;
  u32 j;
  u32 y;
  D_030047DC.fn = a ? (void *)0x080185B5 : (void *)sub_08018544;
  if (D_030047DC.flags & 1)
  {
    if (a)
    {
      { u32 x; i = 0x04000083; x = 0x80; y = *(u8 *)i; x |= y; *(u8 *)i = x; }
      for (i = 0; i <= 7; i = (u8)(i + 1)) {
        vu32 *fifo = (vu32 *)0x040000A4;
        y = D_030047DC.off;
        *fifo = *((u32 *)(((i * 4) + y) + (D_03004DAC - 0x20)));
      }
      DMA_SET(0x040000C8, D_030047DC.off + ((u32)D_03004DAC), 0x040000A4, 0xB6000004);
      REG16(0x04000082) = 0x9A0C;
      DMA_SET(0x040000D4, sub_08018658, 0x03000000, 0x80000070);
    }
    else
    {
      if (*(vs32 *)0x040000D0 < 0)
      {
        REG32(0x040000D0) = 0x08440004;
        REG16(0x040000D2) = 0x440;
      }
      REG16(0x04000082) = 0xB0C;
      DMA_SET(0x040000D4, sub_08018734, 0x03000000, 0x80000070);
    }
    for (j = 0; j < D_030047DC.n; j++)
    {
      if (!(D_0300530C[j].f0 & 1))
        D_0300530C[j].f0 |= 0x10;
    }
  }
  if (a)
    D_030047DC.ptr = D_03005D8C;
  else
    D_030047DC.ptr = 0;
}
