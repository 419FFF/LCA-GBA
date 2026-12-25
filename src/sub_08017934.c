#include "common.h"

/* Sound engine teardown: frees all music channels, stops the sound hardware when
 * no effect channels remain, resets the music player and frees its pattern table. */
#define REG_SOUNDCNT_X (*(vu16 *)0x04000084)
#define REG_DMA3_SRC   ((vu32 *)0x040000D4)
#define REG_TM0CNT_L   (*(vu32 *)0x04000100)

extern struct SoundMixer D_030047DC;     /* mixer state */
extern struct MixerChannel D_0300530C[]; /* channel pool, 0x7C bytes each */
extern struct MusicPlayer D_03005BC4;    /* music player state */
extern u32 D_03005DDC;                   /* free callback pointer */
extern void sub_08017388(u32);           /* set the music channel count */
extern void sub_08019374(u32, u32);      /* call_via_r1: call the function pointer passed second */
extern void sub_08018800(void);          /* sound code DMA-copied to IWRAM at 0x03000000 */

void sub_08017934(void)
{
    u32 i;
    for (i = 0; i < D_030047DC.numChannels; i++)
        D_0300530C[i].status = 1;
    if (D_030047DC.sfxChannels == 0) {
        vu32 *dma;
        REG_SOUNDCNT_X = 0;
        D_030047DC.running = 0;
        dma = REG_DMA3_SRC;
        dma[0] = (u32)sub_08018800;
        dma[1] = 0x03000000;
        dma[2] = 0x80000070;
        dma[2];
        REG_TM0CNT_L = 0;
    }
    sub_08017388(0);
    D_03005BC4.flags = 0;
    D_03005BC4.sampleCounter = 0;
    if (D_03005BC4.unk38) {
        D_03005BC4.unk3C = D_03005BC4.unk38 >> 16;
        D_03005BC4.unk38 = 0;
    }
    if (D_03005BC4.patterns) {
        sub_08019374(D_03005BC4.patterns, D_03005DDC);
        D_03005BC4.patterns = 0;
    }
}
