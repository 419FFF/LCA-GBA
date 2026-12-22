#include "common.h"

#define MENU_ITEM_SIZE 20
#define MENU_ITEM_TEXT_OFFSET 4
#define TEXT_COLOR_NORMAL 14
#define TEXT_COLOR_SELECTED 15

typedef struct { s32 u0; s32 pad; } MenuItemList;
typedef struct {
  s16 x; u16 y;
  void *onDrawFirst;
  void *onDrawSecond;
  MenuItemList *items;
  u8 itemCount;
} Menu;
extern u8 D_03005F8C;                                   /* menu graphics need reloading */
extern struct { u8 pad[0x170]; s32 textTiles; } *D_03000A18;
extern Menu *D_0300410C;                                /* current menu */
extern s8 D_03004110;                                   /* cursor position */
extern Menu D_03005F78;                                 /* top-level menu */
extern u8 D_080311F8[];                                 /* text palette */
extern void sub_08000DFC(s32, void *);                  /* load text tiles and palette */
extern void sub_080006FC(s32, s16, s16, s32, s32);      /* draw a string */
extern void sub_080128E0(void);                         /* handle menu input */
extern void sub_08019370(void *);                       /* call through a function pointer */

/* Per-frame menu update: draws the current menu's items, highlighting the selected one, then handles input. */
void sub_08012B3C(void)
{
  u8 i, row;
  if (D_03005F8C) {
    sub_08000DFC(D_03000A18->textTiles, D_080311F8);
    D_03005F8C = 0;
  }
  if (D_0300410C) {
    row = 0;
    if (D_0300410C->onDrawFirst) sub_08019370(D_0300410C->onDrawFirst);
    if (D_0300410C->onDrawSecond) sub_08019370(D_0300410C->onDrawSecond);
    for (i = 0; i < D_0300410C->itemCount; i++) {
      s32 color = TEXT_COLOR_NORMAL;
      if (i == D_03004110) color = TEXT_COLOR_SELECTED;
      sub_080006FC(*(s32 *)((u8 *)D_0300410C->items + i * MENU_ITEM_SIZE + MENU_ITEM_TEXT_OFFSET), D_0300410C->x, D_0300410C->y + row, color, 0);
      row++;
    }
    sub_080128E0();
  } else {
    D_0300410C = &D_03005F78;
  }
}
