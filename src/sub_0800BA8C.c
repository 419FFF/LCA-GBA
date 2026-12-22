#include "common.h"

typedef struct A { u8 p0[0x2C]; s32 excitement; } Stats;
typedef struct G {
  u8 p0[8]; u32 events; u32 flags; u8 p1[0x1A - 0x10]; u8 mode; u8 p2[0x30 - 0x1B];
  u16 shakeStrength; u16 shakeAngle; u8 p3[0x48 - 0x34]; s32 shakeX; s32 shakeY; u8 p4[0x132 - 0x50]; u8 finished;
} GameState;
extern Stats *D_030001C8;
extern GameState *D_03000A18;   /* game state */
extern s32 D_030009D8;          /* frame counter */
extern s32 D_03005ED8;          /* mood shown by the characters, 0..2 */
extern s16 D_0801F058[];        /* sine table */
double __floatsidf(u16);
double sub_08019B84(double, double);    /* double multiply */
u16 sub_08019444(double);               /* double to u16 */

/* Per-frame logic: the mood follows the excitement meter, which slowly drains, and any screen shake dies down. */
void sub_0800BA8C(void)
{
  GameState *state;
  D_03005ED8 = D_030001C8->excitement / 32;
  if (((u32) D_03005ED8) > 2) D_03005ED8 = 2;
  if (D_03000A18->events & 0x80) {
    D_03000A18->finished = 1;
    D_03000A18->events &= ~0x80;
  }
  if (D_03000A18->finished != 0) D_03000A18->mode = 4;
  if (D_030001C8->excitement > 0x60) D_030001C8->excitement = 0x60;
  if (!(D_03000A18->flags & 0x40)) {
    if ((0 < D_030001C8->excitement) && (!(D_030009D8 & 0x1F))) D_030001C8->excitement--;
  }
  state = D_03000A18;
  if (state->shakeStrength != 0) {
    u16 strength = state->shakeStrength;
    s32 amplitude = strength >> 8;
    s16 *sine = D_0801F058;
    state->shakeY = (sine[state->shakeAngle & 0xFF] * amplitude) / 256;
    state->shakeAngle += 0x20;
    state->shakeAngle &= 0xFF;
    state->shakeStrength = sub_08019444(sub_08019B84(sub_08019B84(__floatsidf(strength), 243.2), 0.00390625));
  } else {
    state->shakeX = state->shakeY = 0;
  }
}
