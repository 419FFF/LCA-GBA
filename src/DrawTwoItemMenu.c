#include "common.h"

/* The active menu: its text lines are pointers stored 0x14 bytes apart. */
struct MenuTextLines {
    u8 pad0[4];
    s32 line0;      /* 0x04 */
    u8 pad1[0x10];
    s32 line1;      /* 0x18 */
};

struct MenuState {
    u8 pad0[0xC];
    struct MenuTextLines *lines; /* 0x0C */
};

extern struct MenuState *D_0300410C;   /* current menu */
extern u8 D_030005CC[];                /* scratch buffer for the extra text line */
extern const char D_08033C54[];        /* "%s" */
extern u8 D_0801AF24(char *, const char *, ...); /* sprintf-like, returns length */
extern u8 *D_08000D58(s32);            /* one line of the current language's text entry 0x68 */
extern void D_08012680(s32, u8, s32);  /* text box frame: row, width, height */
extern u16 D_080006FC(u8 *, s16, s16, u8, s32); /* draw a string at tile (x, y) */

/* Writes the two item lines and an extra line into their buffers, draws a box as
 * wide as the longest line, then draws the extra line centred at row 6. */
void DrawTwoItemMenu(void)
{
  s32 dest0;
  s32 dest1;
  u8 len0;
  u8 len1;
  u8 len2;
  u8 width;

  width = 0;
  dest0 = D_0300410C->lines->line0;
  dest1 = 0U;
  len0 = D_0801AF24((char *) dest0, D_08033C54, D_08000D58(0x23));
  if (((u32) len0) > dest1)
  {
    width = len0;
  }
  dest1 = D_0300410C->lines->line1;
  len1 = D_0801AF24((char *) dest1, D_08033C54, D_08000D58(0x22));
  if (((u32) len1) > ((u32) width))
  {
    width = len1;
  }
  len2 = D_0801AF24((char *) D_030005CC, D_08033C54, D_08000D58(0x59));
  if (((u32) len2) > ((u32) width))
  {
    width = len2;
  }
  D_08012680(6, width, 5);
  D_080006FC(D_030005CC, -1, 6, 0xE, 0);
}
