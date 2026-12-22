#include "common.h"

#define REG_IME (*(vu16 *)0x04000208)
#define REG_IE (*(vu16 *)0x04000200)
struct LinkPacket { u8 data[0x3C]; };
struct Link
{
  u8 unk0[0x14];
  s32 unk14;
  u8 unk18[0x10];
  u8 *unk28;
  u8 *unk2C;
  u32 unk30[4];
  u32 unk40[4];
  struct LinkPacket *unk50[2];
  u8 unk58[8];
  u8 unk60[0x28];
  struct LinkPacket packets[2];
};
extern struct Link D_030044CC;
extern void sub_08019354(void *, void *, u32); /* CpuSet */
extern u8 D_080001E4[];  /* ARM routine run from RAM */
extern u8 D_08000224[];  /* ARM routine run from RAM */
extern u8 D_0300434C[];
extern u8 D_0300438C[];
/* Initialises the link cable: serial port in multiplayer mode, cleared state,
   the ARM routines copied to RAM and the serial interrupt enabled. */
void sub_0801637C(void)
{
  s32 zero;
  s32 i;
  REG_IME = 0;
  REG_IE &= 0xFF3F; /* disable the timer 3 and serial interrupts */
  REG_IME = 1;
  *((vu16 *) 0x04000134) = 0;      /* RCNT */
  *((vu32 *) 0x04000128) = 0x2000; /* SIOCNT: multiplayer mode */
  *((vu16 *) 0x04000128) |= 0x4003; /* serial interrupt, 115200 bps */
  zero = 0;
  sub_08019354(&zero, &D_030044CC, 0x05000040);
  sub_08019354(D_080001E4, D_0300434C, 0x04000010);
  sub_08019354(D_08000224, D_0300438C, 0x04000050);
  D_030044CC.unk14 = -1;
  D_030044CC.unk28 = D_030044CC.unk60;
  D_030044CC.unk2C = D_030044CC.unk60 + 0x14;
  for (i = 0; i < 2; i++)
  {
    D_030044CC.unk30[i] = (u32)&D_030044CC.packets[i];
    D_030044CC.unk40[i] = (u32)&D_030044CC.packets[i] + 0x14;
    D_030044CC.unk50[i] = (struct LinkPacket *)((u8 *)&D_030044CC.packets[i] + 0x28);
  }
  REG_IME = 0;
  REG_IE |= 0x80;
  REG_IME = 1;
}
