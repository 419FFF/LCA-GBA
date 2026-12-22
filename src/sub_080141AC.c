#include "common.h"

#define LINE_END '*'
#define TEXT_X_CENTERED -1
#define LAST_ROW 0x1F

typedef struct
{
  u8 p0[0x14];
  u8 scrollMode;
  u8 p15[0x21];
  u16 scrollTicks;
  u8 p38[0x170];
  u8 *scrollText;                 /* lines ending in '*', then a 0 */
} ScrollState;
typedef struct
{
  u8 p[0x12F];
  u8 f12F;
} ScrollStateB;
extern ScrollState *D_03000A18;
extern s32 D_030009D8;            /* frame counter */
extern s32 D_030042C8;            /* row of the first line */
extern u8 D_030005CC[];           /* line buffer */
extern s16 D_030042CC;
extern u8 D_030042CE;
extern void sub_080006FC(void *, s32, s32, s32, s32);   /* draws a string */

/* Scrolls a multi-line text up the screen one row at a time, and ends the scroll once it has all left the top. */
void sub_080141AC(void)
{
  ScrollState *state = D_03000A18;
  u8 *text = state->scrollText;
  s32 row;
  u8 ch;
  if ((*text) != 0)
  {
    if (!(D_030009D8 & 3))
    {
      u32 ticks = state->scrollTicks + 1;
      state->scrollTicks = ticks;
      if ((ticks & 7) == 0)
      {
        D_030042C8 -= 1;
        state->scrollTicks = 0;
      }
    }
    row = D_030042C8;
    ch = *text;
    if (ch != 0)
    {
      u8 *line = D_030005CC;
      u8 terminator = 0;
      loop:
      {
        u16 length = 0;
        u8 next = ch;
        s32 x = TEXT_X_CENTERED;
        if (next != LINE_END)
        {
          do
          {
            D_030005CC[length++] = next;
            text++;
            next = *text;
          }
          while (next != LINE_END);
        }
        text++;
        line[length] = terminator;
        sub_080006FC(line, x, (s16) row, 0xE, terminator);
        row++;
        if (row <= LAST_ROW)
        {
          ch = *text;
          if (ch != 0)
          {
            goto loop;
          }
        }
      }

      if ((*text) != 0)
      {
        return;
      }
    }
    if (row < 0)
    {
      ((ScrollStateB *) D_03000A18)->f12F = 0;
      D_03000A18->scrollMode = 0;
      D_030042CC = (D_030042CE = 0);
    }
  }
}
