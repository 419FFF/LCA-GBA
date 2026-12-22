#include "common.h"

extern void sub_08019350(u32, u32, u32);   /* CpuFastSet-style copy: source, destination, words */
typedef struct { u32 src; u16 size; u16 pad; } TileCopy;
typedef struct { u8 pad0[0x1A]; u8 state; } Game;
extern u8 D_030032AC;          /* sprite graphics are ready to upload */
extern Game *D_03000A18;
extern u16 D_030032B6;         /* number of queued tile copies */
extern TileCopy *D_030032C4;   /* queued tile copies */
extern u8 D_030001CC[];        /* shadow OAM */
#define DmaSet3(src, dest, control) { vu32 *dmaRegs = (vu32 *)0x040000D4; dmaRegs[0] = (vu32)(src); dmaRegs[1] = (vu32)(dest); dmaRegs[2] = (vu32)(control); dmaRegs[2]; }
/* Uploads the queued sprite tiles (at most 32 KB) to object VRAM, then the shadow OAM to OAM.
 * The link game (state 5) copies with sub_08019350 instead of DMA, and uploads every time. */
void sub_08000FC8(void)
{
  u16 vramOffset = 0;
  s32 i;
  if (D_030032AC != 0)
  {
    if (D_03000A18->state == 5)
    {
      for (i = 0; i < D_030032B6 && vramOffset + D_030032C4[i].size <= 0x7FFF; i++)
      {
        sub_08019350(D_030032C4[i].src, 0x06010000 + vramOffset, D_030032C4[i].size >> 2);
        vramOffset += D_030032C4[i].size;
      }
      sub_08019350((u32) D_030001CC, 0x07000000, 0x100);
    }
    else
    {
      u8 *oam;
      u16 *count;
      i = 0;
      count = &D_030032B6;
      oam = D_030001CC;
      for (; i < *count && vramOffset + D_030032C4[i].size <= 0x7FFF; i++)
      {
        DmaSet3(D_030032C4[i].src, 0x06010000 + vramOffset, 0x84000000 | (D_030032C4[i].size >> 2));
        vramOffset += D_030032C4[i].size;
      }
      DmaSet3(oam, 0x07000000, 0x84000100);
    }
    if (D_03000A18->state != 5)
      D_030032AC = 0;
  }
}
