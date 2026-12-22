#include "common.h"

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
#define DMA_SET(base, src, dst, cnt) { volatile u32 *d = (volatile u32 *)(base); d[0] = (u32)(src); d[1] = (u32)(dst); d[2] = (cnt); d[2]; }
#define REG_ADDR_SOUNDCNT_H  0x04000082
#define REG_ADDR_FIFO_B      0x040000A4
#define REG_ADDR_DMA2        0x040000C8
#define REG_ADDR_DMA2CNT     0x040000D0
#define REG_ADDR_DMA3        0x040000D4
#define SOUND_ENABLED 1
typedef struct { u32 flags; u8 p[0xC]; u32 bufferOffset; void *rightBuffer; u8 q[0xC]; void *callback; u8 r[4]; u32 numVoices; } SoundState;
typedef struct { u32 flags; u8 pad[0x78]; } Voice;
extern SoundState D_030047DC;
extern void sub_08018544(void);
extern void sub_08018658(void);     /* stereo mixer, copied to IWRAM */
extern void sub_08018734(void);     /* mono mixer, copied to IWRAM */
extern Voice D_0300530C[];
extern u8 D_03004DAC[];             /* FIFO B sample buffer */
extern u8 D_03005D8C[];
/* Switches the sound engine between stereo (both Direct Sound FIFOs) and mono output. */
void sub_08017508(s32 stereo)
{
  u32 i;
  u32 j;
  u32 offset;
  D_030047DC.callback = stereo ? (void *)0x080185B5 /* code address, no symbol */ : (void *)sub_08018544;
  if (D_030047DC.flags & SOUND_ENABLED)
  {
    if (stereo)
    {
      /* reset FIFO B */
      { u32 x; i = REG_ADDR_SOUNDCNT_H + 1; x = 0x80; offset = *(u8 *)i; x |= offset; *(u8 *)i = x; }
      for (i = 0; i <= 7; i = (u8)(i + 1)) {
        vu32 *fifo = (vu32 *)REG_ADDR_FIFO_B;
        offset = D_030047DC.bufferOffset;
        *fifo = *((u32 *)(((i * 4) + offset) + (D_03004DAC - 0x20)));
      }
      DMA_SET(REG_ADDR_DMA2, D_030047DC.bufferOffset + ((u32)D_03004DAC), REG_ADDR_FIFO_B, 0xB6000004);
      REG16(REG_ADDR_SOUNDCNT_H) = 0x9A0C;
      DMA_SET(REG_ADDR_DMA3, sub_08018658, 0x03000000, 0x80000070);
    }
    else
    {
      if (*(vs32 *)REG_ADDR_DMA2CNT < 0)   /* DMA2 still running: stop it */
      {
        REG32(REG_ADDR_DMA2CNT) = 0x08440004;
        REG16(REG_ADDR_DMA2CNT + 2) = 0x440;
      }
      REG16(REG_ADDR_SOUNDCNT_H) = 0xB0C;
      DMA_SET(REG_ADDR_DMA3, sub_08018734, 0x03000000, 0x80000070);
    }
    for (j = 0; j < D_030047DC.numVoices; j++)
    {
      if (!(D_0300530C[j].flags & 1))
        D_0300530C[j].flags |= 0x10;
    }
  }
  if (stereo)
    D_030047DC.rightBuffer = D_03005D8C;
  else
    D_030047DC.rightBuffer = 0;
}
