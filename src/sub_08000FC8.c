#include "common.h"

extern void sub_08019350(u32, u32, u32);
typedef struct { u32 src; u16 size; u16 pad; } E;
typedef struct { u8 p[0x1A]; u8 st; } S;
extern u8 D_030032AC;
extern S *D_03000A18;
extern u16 D_030032B6;
extern E *D_030032C4;
extern u8 D_030001CC[];
#define DmaSet3(src, dest, control) { vu32 *dmaRegs = (vu32 *)0x040000D4; dmaRegs[0] = (vu32)(src); dmaRegs[1] = (vu32)(dest); dmaRegs[2] = (vu32)(control); dmaRegs[2]; }
void sub_08000FC8(void)
{
  u16 off = 0;
  s32 i;
  if (D_030032AC != 0)
  {
    if (D_03000A18->st == 5)
    {
      for (i = 0; i < D_030032B6 && off + D_030032C4[i].size <= 0x7FFF; i++)
      {
        sub_08019350(D_030032C4[i].src, 0x06010000 + off, D_030032C4[i].size >> 2);
        off += D_030032C4[i].size;
      }
      sub_08019350((u32) D_030001CC, 0x07000000, 0x100);
    }
    else
    {
      u8 *p;
      u16 *n;
      i = 0;
      n = &D_030032B6;
      p = D_030001CC;
      for (; i < *n && off + D_030032C4[i].size <= 0x7FFF; i++)
      {
        DmaSet3(D_030032C4[i].src, 0x06010000 + off, 0x84000000 | (D_030032C4[i].size >> 2));
        off += D_030032C4[i].size;
      }
      DmaSet3(p, 0x07000000, 0x84000100);
    }
    if (D_03000A18->st != 5)
      D_030032AC = 0;
  }
}
