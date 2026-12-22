#include "common.h"

extern u16 D_03003D18;
extern u16 D_030032B4;
extern u16 D_03003D1A;
extern u8 D_030032AC;
extern u16 D_03003D1E;
extern u32 D_03003518[];
extern u8 *D_030032C0;
extern void *D_030032B0;
extern void *D_030032BC;
extern void *D_030033D4;
extern u16 D_03003D20;
extern u16 D_030032B6;

static inline void ResetLists(void)
{
  D_030032B0 = 0;
  D_030032BC = 0;
  D_030033D4 = 0;
}

void sub_08004A60(void)
{
  u16 i;
  for (i = 0; i <= 0x1FF; i++)
    D_03003518[i] = (u32)(D_030032C0 + i * 0x140);
  D_03003D18 = 0x1FF;
  D_030032B4 = 0;
  ResetLists();
  D_03003D1A = 0;
  D_030032AC = 0;
  D_03003D1E = 0;
  D_03003D20 = 0;
  D_030032B6 = 0;
}
