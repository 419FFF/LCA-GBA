#include "common.h"

#define REG16(a) (*(volatile u16 *)(a))
#define REG32(a) (*(volatile u32 *)(a))
#define DMA_SET(base, src, dst, cnt) { volatile u32 *d = (volatile u32 *)(base); d[0] = (u32)(src); d[1] = (u32)(dst); d[2] = (cnt); d[2]; }
typedef struct { u32 running; s32 sampleRate; u32 unk8; u32 mixBuffer; u32 bufferSize; u32 stereo; } SoundEngine;
extern SoundEngine D_030047DC;
extern u32 D_0300480C[];        /* mix buffer */
extern u32 D_03004D8C[];        /* second sound buffer */
extern u8 D_03004DAC[];         /* sample data fed to the FIFOs */
extern void sub_08019354(u32 *, void *, u32);   /* CpuSet */
extern s32 sub_08019358(s32, s32);              /* Div */
extern void sub_08018658(void);                 /* stereo mixer code */
extern void sub_08018734(void);                 /* mono mixer code */

/* Starts the sound engine: clears its buffers, sets up FIFO DMA and timer 0, and copies the mixer to IWRAM. */
void sub_080176F0(void)
{
    u32 zeroA;
    u32 zeroB;
    u8 i;
    u32 k, y;
    SoundEngine *engine = &D_030047DC;
    u32 running = engine->running & 1;
    if (running != 0)
        return;
    zeroA = running;
    sub_08019354(&zeroA, D_0300480C, 0x05000160);
    zeroB = running;
    sub_08019354(&zeroB, D_03004D8C, 0x05000160);
    engine->mixBuffer = (u32)D_0300480C;
    engine->running = 1;
    /* reset FIFO A (high byte of SOUNDCNT_H) */
    { vu8 *r = (vu8 *)0x04000083; u32 x = 8; x |= *r; do { *r = x; } while (0); }
    for (i = 0; i <= 7; i++)
        REG32(0x040000A0) = D_03004D8C[i];

    /* DMA1 feeds FIFO A */
    DMA_SET(0x040000BC, D_03004DAC, 0x040000A0, 0xB6000004);
    /* timer 0 runs at the sample rate */
    REG32(0x04000100) = ((u16)(-sub_08019358(0x01000000, D_030047DC.sampleRate))) | 0x800000;
    REG16(0x04000084) = 0x80;   /* SOUNDCNT_X: sound on */
    if (D_030047DC.stereo != 0)
    {
        /* reset FIFO B */
        { u32 x; k = 0x04000083; x = 0x80; y = *(u8 *)k; x |= y; *(u8 *)k = x; }
        for (k = 0; k <= 7; k = (u8)(k + 1))
        {
            vu32 *fifo = (vu32 *)0x040000A4;
            y = D_030047DC.bufferSize;
            *fifo = *((u32 *)(((k * 4) + y) + (D_03004DAC - 0x20)));
        }
        /* DMA2 feeds FIFO B */
        DMA_SET(0x040000C8, D_030047DC.bufferSize + ((u32)D_03004DAC), 0x040000A4, 0xB6000004);
        REG16(0x04000082) = 0x9A00;
        DMA_SET(0x040000D4, sub_08018658, 0x03000000, 0x80000070);
    }
    else
    {
        REG16(0x04000082) = 0xB00;
        DMA_SET(0x040000D4, sub_08018734, 0x03000000, 0x80000070);
    }
}
