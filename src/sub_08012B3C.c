#include "common.h"

typedef struct { s32 u0; s32 pad; } Item;
typedef struct {
  s16 x; u16 y;
  void *cb1;
  void *cb2;
  Item *items;
  u8 count;
} Menu;
extern u8 D_03005F8C;
extern struct { u8 pad[0x170]; s32 v; } *D_03000A18;
extern Menu *D_0300410C;
extern s8 D_03004110;
extern Menu D_03005F78;
extern u8 D_080311F8[];
extern void sub_08000DFC(s32, void *);
extern void sub_080006FC(s32, s16, s16, s32, s32);
extern void sub_080128E0(void);
extern void sub_08019370(void *);

void sub_08012B3C(void)
{
  u8 i, n;
  if (D_03005F8C) {
    sub_08000DFC(D_03000A18->v, D_080311F8);
    D_03005F8C = 0;
  }
  if (D_0300410C) {
    n = 0;
    if (D_0300410C->cb1) sub_08019370(D_0300410C->cb1);
    if (D_0300410C->cb2) sub_08019370(D_0300410C->cb2);
    for (i = 0; i < D_0300410C->count; i++) {
      s32 c = 14;
      if (i == D_03004110) c = 15;
      sub_080006FC(*(s32 *)((u8 *)D_0300410C->items + i * 20 + 4), D_0300410C->x, D_0300410C->y + n, c, 0);
      n++;
    }
    sub_080128E0();
  } else {
    D_0300410C = &D_03005F78;
  }
}
