#include "common.h"

typedef struct 
{
  u8 pad0[4];
  vs32 unk4;
  vs32 unk8;
  vs32 unkC;
  vs32 unk10;
  s16 unk14;
  u8 pad16[8];
  s16 unk1E;
  volatile s16 unk20;
  u8 pad22[2];
  volatile s16 unk24;
} S;
extern S D_030045DC;
extern vu16 D_03006554;
extern vu16 D_030046D4[2][16];
extern vu16 D_03004754[2][16];
extern vu16 D_03004604[16];
extern vu16 D_030047D8;
extern vu16 D_030046CA;
extern vu16 D_030046CC;
extern vu16 D_030046CE;
extern vu16 D_030046D0;
extern vu8 D_030046C8;
extern u16 D_03004684[6];
void sub_08016FF4(void)
{
  u16 i;
  s32 t;
  if (D_03006554 != 0)
  {
    t = D_030045DC.unk4;
    while (t == D_030045DC.unk4) { ; }
  }
  for (i = 0; i <= 0xF; i++)
  {
    D_030046D4[0][i] = 0;
    D_030046D4[1][i] = 0;
    D_03004754[0][i] = 0;
    D_03004754[1][i] = 0;
    D_03004604[i] = 0;
  }
  D_030047D8 = 0;
  D_03004684[0] = 0;
  D_03004684[1] = 0;
  D_03004684[2] = 0x3923;
  D_03004684[3] = 0;
  D_03004684[4] = 0;
  D_03004684[5] = 0;
  D_030046CA = 0;
  D_030046CC = 0;
  D_030046CE = 0;
  D_030046C8 = 0;
  D_030046D0 = 0;
  D_030045DC.unkC = 1;
  D_030045DC.unk10 = 0;
  D_030045DC.unk1E = 3;
  if (D_03006554 != 0)
  {
    t = D_030045DC.unk4;
    while (t == D_030045DC.unk4) { ; }
  }
  D_030045DC.unk20 = 1;
  D_030045DC.unk8 = 0;
  D_030045DC.unk24 = 0;
  D_030045DC.unk14 = 0;
}
