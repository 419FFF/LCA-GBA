#include "common.h"

typedef struct {
  u8 pad0[0xDD]; u8 unkDD; u8 padDE[4]; u8 unkE2[4]; s8 unkE6; u8 unkE7; u8 unkE8; u8 padE9[3];
  u16 unkEC; u16 unkEE; u16 unkF0; u16 unkF2; u16 unkF4; u16 unkF6; u16 unkF8; u16 unkFA; u16 unkFC;
  u8 padFE[0x38]; u8 unk136[1];
} Gm;
extern Gm *D_03000A18;
#define G D_03000A18
extern s16 D_03004334[];
extern u8 D_03004348;
extern u8 D_03004349;
extern u8 D_0300434A;
extern u16 D_030009D6;
extern u8 D_030005CC[];
extern u8 D_08033D7C[];
extern u8 D_08033D80[];
extern u8 D_08033D8C[];
extern u8 D_08033D94[];
extern u8 D_08033DA0[];
extern u8 D_08033DAC[];
extern void *D_03006530[];
extern void sub_080006FC(void *, s32, s16, s32, s32);
extern s32 sub_08000D58(s32);
extern void sub_0800AC2C(u8, void *);
extern u8 sub_0800AC94(void *);
extern void sub_0801835C(s32, s32, s32);
extern void sub_0801AF24(void *, void *, ...);

s32 sub_080156C8(void)
{
  s8 sel = -1;
  s32 ret = 0;
  u16 i;

  if (G->unkE6 == -1)
  {
    sub_0801AF24(D_030005CC, D_08033D7C, sub_08000D58(0x32));
    sub_080006FC(D_030005CC, -1, 10, 15, ret);
  }
  else
  {
    if (G->unkE7 != 0)
    {
      if (G->unkE2[G->unkE6] > 3)
      {
        sel = G->unkE6;
        D_03004349 = 1;
      }
      else
      {
        D_03004349 = ret;
      }
    }
    else
    {
      for (i = 0; i < D_03004334[0]; i++)
      {
        if (G->unkE2[i] > 2)
        {
          if (sel != -1)
          {
            G->unkE7 = 1;
            D_03004349 = 0;
          }
          else
          {
            sel = i;
            D_03004349 = 1;
          }
        }
      }
    }
    sub_0801AF24(D_030005CC, D_08033D80, sub_08000D58(0x33), D_03004348 + 1, sub_08000D58(0x34));
    sub_080006FC(D_030005CC, -1, 5, 15, 0);
    sub_0801AF24(D_030005CC, D_08033D8C, sub_08000D58(8), G->unkE6 + 1);
    sub_080006FC(D_030005CC, -1, 6, 14, 0);
    sub_0801AF24(D_030005CC, D_08033D7C, sub_08000D58(0x35));
    sub_080006FC(D_030005CC, -1, 8, 15, 0);
    for (i = 0; i < D_03004334[0]; i++)
    {
      sub_0801AF24(D_030005CC, D_08033D94, sub_08000D58(8), i + 1, G->unkE2[i]);
      sub_080006FC(D_030005CC, -1, i + 10, 14, 0);
    }
    if (D_03004349 != 0)
    {
      sub_0801AF24(D_030005CC, D_08033DA0, sub_08000D58(0x36), sub_08000D58(8), sel + 1);
      sub_080006FC(D_030005CC, -1, i + 11, 15, 0);
    }
  }
  {
    u32 timer = G->unkF4;
    if ((i = timer) == 0)
    {
      s32 flag = D_03004349;
      if (flag != 0)
      {
        u8 *buf = D_030005CC;
        u8 *fmt = D_08033D7C;
        s32 str;
        sub_0801AF24(buf, fmt, sub_08000D58(0x37));
        sub_080006FC(buf, -1, 0x11, 14, i);
        if (G->unkE8)
          str = sub_08000D58(0x22);
        else
          str = sub_08000D58(0x23);
        sub_0801AF24(buf, fmt, str);
        sub_080006FC(D_030005CC, -1, 0x12, 14, 0);
        if (D_030009D6 & 0x30)
          G->unkE8 ^= 1;
        if (D_030009D6 & 1)
        {
          if (G->unkE8 != 0)
          {
            G->unkDD = 5;
            ret = 2;
          }
          else
          {
            ret = 3;
          }
        }
      }
      else
      {
        sub_0801AF24(D_030005CC, D_08033DAC, 0x23, sub_08000D58(0x57));
        if (D_03004334[1] == 0)
          sub_080006FC(D_030005CC, -1, 0x13, 14, flag);
        if (D_030009D6 & 0x10)
        {
          if (++D_0300434A == 8)
            D_0300434A = flag;
          sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_030009D6 & 0x20)
        {
          if (--D_0300434A == 0xFF)
            D_0300434A = 7;
          sub_0801835C(0x1E, 0x3F, 0);
        }
        if (D_030009D6 & 1)
        {
          D_03004348++;
          G->unkEC = 0;
          G->unkEE = 0;
          G->unkF0 = 0;
          G->unkF2 = 0;
          G->unkF6 = 0;
          G->unkF8 = 0;
          G->unkFA = 0;
          G->unkFC = 0;
          ret = 1;
        }
        sub_0800AC2C(sub_0800AC94(D_03006530[D_0300434A]), G->unk136);
        sub_0801AF24(D_030005CC, D_08033D7C, sub_08000D58(0x11));
        sub_080006FC(D_030005CC, -1, 0x10, 15, 0);
        sub_0801AF24(D_030005CC, D_08033D7C, G->unk136);
        sub_080006FC(D_030005CC, -1, 0x11, 14, 0);
      }
    }
    else
    {
      G->unkF4 = timer - 1;
    }
  }
  return ret;
}
