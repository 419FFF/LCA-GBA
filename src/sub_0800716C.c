#include "common.h"

struct Game
{
  u8 pad[0x1A0];
  s32 table;
  s32 savedTable;
};
extern s32 *D_030001C8;       /* timed variables */
extern struct Game *D_03000A18;
extern u8 D_03003FC4[];       /* shuffled table of the values 0..7 */
extern s32 sub_08000DC8();    /* random number */
/* Script command: starts timed variable args[0] with duration args[1]; number 13 also swaps in a shuffled table while it runs. */
void sub_0800716C(u8 *args)
{
  u32 next;
  u8 i;
  switch (args[0])
  {
    case 1:
      D_030001C8[1] = (4 * args[1]) * 150;
      break;

    case 13:
      { u32 random = (u32)sub_08000DC8() << 24;
      u32 mask = 0x07000000;
      mask &= random;
      next = mask >> 24; }
      for (i = 0; i <= 3; i++)
    {
      D_03003FC4[i] = next;
      D_03003FC4[i] &= 7;
      D_03003FC4[i + 4] = (next + 1) & 7;
      next = (next + 2) & 7;
    }

      if (D_030001C8[args[0]] == 0)
    {
      D_03000A18->savedTable = D_03000A18->table;
      D_03000A18->table = (s32) D_03003FC4;
    }
      D_030001C8[args[0]] = args[1] * 60;
      break;

    default:
      D_030001C8[args[0]] = args[1];
      break;

  }

}
