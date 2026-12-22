#include "common.h"

#define A_BUTTON 0x01
#define DPAD_RIGHT 0x10
#define DPAD_LEFT 0x20

struct GameState { u8 unk0[0x25]; s8 option; u8 optionValue; };
extern u16 D_030009D0;                 /* newly pressed buttons */
extern struct GameState *D_03000A18;

/* Cycles a three-way menu option with A/Right and Left, and stores the value that the chosen entry stands for. */
void sub_080137E0(void)
{
  if (D_030009D0 & (A_BUTTON | DPAD_RIGHT))
    D_03000A18->option++;
  else if (D_030009D0 & DPAD_LEFT)
    D_03000A18->option--;
  D_03000A18->option = D_03000A18->option > 2 ? 0 : (D_03000A18->option < 0 ? 2 : D_03000A18->option);
  switch (D_03000A18->option) {
    case 0: D_03000A18->optionValue = 3; break;
    case 1: D_03000A18->optionValue = 1; break;
    case 2: D_03000A18->optionValue = 0; break;
  }
}
