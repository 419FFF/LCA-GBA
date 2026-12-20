#include "common.h"

typedef struct 
{
  u8 pad[0x14];
  u16 f14;
  u16 pad2;
  vu16 f18;
  vu16 f1A;
  u16 pad3;
  u16 f1E;
  vu16 f20;
} S;
extern S D_030045DC;
extern vu16 D_04000130;
extern vu16 D_03006550;
extern vu16 D_03006552;
extern vu16 D_03004624;
extern vu16 D_0300462C;
extern vu16 D_030047DA;
extern vu16 D_030047D6;
extern vu16 D_030047D4;
extern u16 D_030045D4;
extern vu8 D_030046C8;
extern vu8 D_030044CC;
extern vu16 D_030046CA;
extern vu16 D_030046CC;
extern vu16 D_030046CE;
extern u16 D_030046D0;
extern vu16 D_030046D2;
extern vu16 D_030045CC;
extern u16 sub_080168D0(s32);
extern void sub_08016704(void);
extern void sub_0801637C(void);
extern void sub_080166EC(void);
u16 sub_08016E38(s32 arg)
{
  u16 k;
  int p;
  int v;
  k = 0x3FF ^ D_04000130;
  k = k & 0xFCFF;
  D_03006552 = (p = k & (~D_03006550));
  D_03006550 = k;
  if (D_030045DC.f18 == 0)
  {
    D_03004624;
    D_03004624 = k;
    D_0300462C;
    D_0300462C = p;
  }
  D_030047DA = 0;
  D_030047D6 = D_030045DC.f1A;
  D_030045DC.f1A = 0;
  D_030045DC.f1A = sub_080168D0(arg);
  D_030045DC.f1A = D_030045DC.f1A | D_030047D4;
  D_030047D4 = 0;
  if ((D_030047DA & D_030045D4) != D_030045D4)
  {
    D_030045DC.f1A = 1;
  }
  D_030046C8++;
  if (D_030046C8 == 0)
  {
    D_030046CA = D_030046CC;
    D_030046CC = 0;
    D_030046CE = 0;
  }
  if (D_030045DC.f1A != 0 && arg == 1)
  {
    v = D_030046CC + 1;
    D_030046CC = v;
    if ((u16)v > 0x64)
    {
      if (D_030046CE == 0)
      {
        sub_08016704();
        sub_0801637C();
        if (D_030045DC.f18 == 0)
        {
          D_030044CC = 8;
        }
        sub_080166EC();
        D_030046CE = arg;
        D_030046C8 = 0;
        D_030045DC.f1E = arg;
      }
      else if (D_030046CA > 0x64)
      {
        D_030046D0 = arg;
      }
    }
  }
  if ((D_030045DC.f1A != 0 && D_030047D6 != 0) || D_030046D0 != 0)
  {
    v = D_030046D2 + 1;
    D_030046D2 = v;
    if ((u16)v > 0x78)
    {
      D_030047D4++;
    }
  }
  else if (D_030046D2 != 0)
  {
    D_030046D2 = D_030046D0;
  }
  if (D_030047D4 != 0)
  {
    v = D_030045CC + 1;
    D_030045CC = v;
    if ((u16)v > 0x78)
    {
      D_030045DC.f14 = 1;
    }
  }
  D_030045DC.f20 = 0;
  return D_030045DC.f1A;
}
