#include "common.h"

#define BOX_WIDTH 0x1C
#define BOX_ROWS 2
#define BOX_TOP_ROW 0x11
#define LINE_BREAK '*'
#define KEY_A 1
#define KEYS_EXCEPT_A 0x3FE

extern struct
{
  u8 pad[0x36];
  s16 f36;
} *D_03000A18;
extern u8 D_030005CC[];             /* text buffer */
extern vu16 D_030009D0;             /* keys pressed */
extern void sub_080006FC(u8 *, s16, s16, s32, s32);   /* draws a string */

/* Prints one word-wrapped page of a text box. Returns 1 to close the box; A sets *nextPage if text remains. */
int sub_080148A4(u8 *text, u8 **nextPage)
{
  s32 column = 0;
  s32 line = 0;
  u8 ch;
  D_03000A18->f36 = 0xFFFC;
  while ((ch = *text) != 0)
  {
    u16 wordLength = 0;
    u8 *wordEnd = text;
    if (column > BOX_WIDTH - 1)
    {
      column = 0;
      line++;
    }
    if (line > BOX_ROWS - 1)
    {
      break;
    }
    while ((((*wordEnd) != ' ') && ((*wordEnd) != LINE_BREAK)) && ((*wordEnd) != 0))
    {
      wordLength++;
      wordEnd++;
    }

    if ((column + wordLength) > BOX_WIDTH)
    {
      column = BOX_WIDTH;
      continue;
    }
    if ((*text) == LINE_BREAK)
    {
      column = BOX_WIDTH;
    }
    else
      if ((*text) == ' ')
    {
      if (column != 0)
      {
        column++;
      }
    }
    else
    {
      D_030005CC[0] = *text;
      D_030005CC[1] = 0;
      column++;
      sub_080006FC(D_030005CC, column, line + BOX_TOP_ROW, 0xE, 0);
    }
    text++;
  }

  if (D_030009D0 & KEY_A)
  {
    if (!(*text))
    {
      goto close;
    }
    *nextPage = text;
  }
  if (!(D_030009D0 & KEYS_EXCEPT_A))
  {
    return 0;
  }
  close:
  return 1;

}
