#include "common.h"

#define REG_IME (*(vu16 *)0x04000208)
#define REG_IE (*(vu16 *)0x04000200)
struct E { u8 d[0x3C]; };
struct Link
{
  u8 pad0[0x14];
  s32 f14;
  u8 pad18[0x10];
  u8 *f28;
  u8 *f2C;
  u32 f30[4];
  u32 f40[4];
  struct E *f50[2];
  u8 pad58[8];
  u8 f60[0x28];
  struct E f88[2];
};
extern struct Link D_030044CC;
extern void sub_08019354(void *, void *, u32);
extern u8 D_080001E4[];
extern u8 D_08000224[];
extern u8 D_0300434C[];
extern u8 D_0300438C[];
void sub_0801637C(void)
{
  s32 zero;
  s32 i;
  REG_IME = 0;
  REG_IE &= 0xFF3F;
  REG_IME = 1;
  *((vu16 *) 0x04000134) = 0;
  *((vu32 *) 0x04000128) = 0x2000;
  *((vu16 *) 0x04000128) |= 0x4003;
  zero = 0;
  sub_08019354(&zero, &D_030044CC, 0x05000040);
  sub_08019354(D_080001E4, D_0300434C, 0x04000010);
  sub_08019354(D_08000224, D_0300438C, 0x04000050);
  D_030044CC.f14 = -1;
  D_030044CC.f28 = D_030044CC.f60;
  D_030044CC.f2C = D_030044CC.f60 + 0x14;
  for (i = 0; i < 2; i++)
  {
    D_030044CC.f30[i] = (u32)&D_030044CC.f88[i];
    D_030044CC.f40[i] = (u32)&D_030044CC.f88[i] + 0x14;
    D_030044CC.f50[i] = (struct E *)((u8 *)&D_030044CC.f88[i] + 0x28);
  }
  REG_IME = 0;
  REG_IE |= 0x80;
  REG_IME = 1;
}
