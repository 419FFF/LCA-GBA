#include "common.h"

#define KEY_A      0x01
#define KEY_B      0x02
#define KEY_START  0x08
#define KEY_RIGHT  0x10
#define KEY_LEFT   0x20
#define KEY_UP     0x40
#define KEY_DOWN   0x80

#define ITEM_OPTION  1 /* callback runs on A, left and right */
#define ITEM_SUBMENU 2
#define ITEM_SKIP    4 /* cursor passes over it */
#define ITEM_ACTION  8 /* callback runs on A */

typedef struct Menu Menu;
typedef struct MenuItem
{
  u16 flags;
  u8 pad2[6];
  void (*callback)(void);
  Menu *submenu;
  u8 pad10[4];
} MenuItem;
struct Menu
{
  u8 pad0[0xC];
  MenuItem *items;
  u8 itemCount;
};
typedef struct { u8 pad0[0x1A]; u8 linkState; u8 muteBackSound; u8 pad1C[0x150]; u32 textTiles; } Game;
typedef struct { u8 pad0[0xFC]; u16 newKeys; } Player;

extern u16 D_030009D0;          /* keys newly pressed */
extern Game *D_03000A18;
extern Player *D_03000A1C[];    /* players */
extern Menu *D_0300410C;        /* current menu */
extern s8 D_03004110;           /* cursor position */
extern s16 D_03004334;          /* player count */
extern Menu D_03005F78;         /* top-level menu */
extern u8 D_03005F8C;           /* menu palette needs reloading */
extern void sub_0801835C(s32, s32, s32);  /* play sound: id, volume, channel */
extern void sub_08000DFC(u32, void *);    /* load text tiles and palette */
extern u8 D_080311B8[];         /* text palette */
extern void _call_via_r0_08019370(void (*)(void));

/* Menu input: moves the cursor, runs item callbacks, enters and leaves menus. */
void sub_080128E0(void)
{
  u16 savedKeys = D_030009D0;
  MenuItem *item;
  if (D_03000A18->linkState == 5)
  {
    u16 i;
    /* any player may drive the menu, but the second one cannot press Start */
    D_030009D0 = 0;
    D_03000A1C[1]->newKeys &= 0xFFFF & ~KEY_START;
    for (i = 0; (s32)i < D_03004334; i++)
      D_030009D0 |= D_03000A1C[i]->newKeys;
  }
  if (D_030009D0 & (KEY_RIGHT | KEY_LEFT))
  {
    Menu *menu;
    s32 cursor;
    MenuItem *items;
    sub_0801835C(0x1E, 0x3F, 0);
    menu = D_0300410C;
    cursor = D_03004110;
    items = menu->items;
    item = (MenuItem *)((u8 *)(cursor * sizeof(MenuItem)) + (u32)items);
    if ((item->flags & ITEM_OPTION) && item->callback != 0)
      _call_via_r0_08019370(item->callback);
  }
  if (D_030009D0 & KEY_UP)
  {
    Menu *menu;
    sub_0801835C(0x1E, 0x3F, 0);
    if ((--D_03004110) < 0)
      D_03004110 = D_0300410C->itemCount - 1;
    menu = D_0300410C;
    if (menu->items[D_03004110].flags & ITEM_SKIP)
    {
      if ((--D_03004110) < 0)
        D_03004110 = menu->itemCount - 1;
    }
  }
  if (D_030009D0 & KEY_DOWN)
  {
    Menu *menu;
    s32 cursor;
    sub_0801835C(0x1E, 0x3F, 0);
    cursor = ++D_03004110;
    menu = D_0300410C;
    if (cursor >= menu->itemCount)
      D_03004110 = 0;
    if (menu->items[D_03004110].flags & ITEM_SKIP)
    {
      if ((++D_03004110) >= menu->itemCount)
        D_03004110 = 0;
    }
  }
  if (D_030009D0 & KEY_A)
  {
    Menu *menu;
    s32 cursor;
    MenuItem *items;
    sub_0801835C(4, 0x3F, 0);
    menu = D_0300410C;
    cursor = D_03004110;
    items = menu->items;
    item = (MenuItem *)((u8 *)(cursor * sizeof(MenuItem)) + (u32)items);
    if (item->flags & ITEM_SUBMENU)
    {
      D_0300410C = item->submenu;
      D_03004110 = 0;
    }
    else if (item->flags & ITEM_OPTION)
    {
      if (item->callback != 0)
        _call_via_r0_08019370(item->callback);
    }
    else if (item->flags & ITEM_ACTION)
    {
      if (item->callback != 0)
        _call_via_r0_08019370(item->callback);
    }
  }
  if (D_030009D0 & KEY_B)
  {
    if (D_03000A18->muteBackSound == 0)
      sub_0801835C(4, 0x3F, 0);
    if (D_0300410C != &D_03005F78)
    {
      D_0300410C = &D_03005F78;
      D_03004110 = 0;
    }
  }
  if (D_030009D0 & KEY_START)
  {
    sub_0801835C(0x1B, 0x3F, 0);
    D_0300410C = &D_03005F78;
    D_03004110 = 0;
    D_03005F8C = 1;
    sub_08000DFC(D_03000A18->textTiles, D_080311B8);
  }
  D_030009D0 = savedKeys;
}
