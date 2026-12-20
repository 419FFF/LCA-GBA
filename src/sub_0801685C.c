#include "common.h"

extern u16 D_030047D4;
extern u16 D_030046D2;
extern u16 D_030045CC;
extern u16 D_03004684[6];
typedef struct { u8 pad[0x1A]; vu16 f1A; } T;
extern T D_030045DC;
s32 sub_08016754(u16);
s32 sub_0801685C(u16 a)
{
  s32 r = sub_08016754(a);
  switch (r)
  {
    case 0:
      D_030047D4 = r;
      D_030046D2 = r;
      D_030045CC = r;
      D_03004684[0] = r;
      D_03004684[1] = r;
      D_03004684[2] = 0x3923;
      D_03004684[3] = r;
      D_03004684[4] = r;
      D_03004684[5] = r;
      D_030045DC.f1A = r;
      return 0;
    case 4:
      return 4;
    case 5:
      return 5;
    case 3:
      ;
    return r;
  }
}
