#include "common.h"

typedef struct Ctx
{
  u8 pad[0x78];
  u32 r[12];
  struct Ctx *next;
} Ctx;
extern Ctx *D_030032B8;
extern Ctx *D_030001C4;
extern Ctx *D_030001C8;
void sub_08006C20(u8 *a)
{
  Ctx *new_var2[2];
  switch (a[2])
  {
    case 0:
      new_var2[0] = D_030032B8;
      new_var2[0]->r[a[0]] = new_var2[0]->r[a[1]];
      break;

    case 1:
      new_var2[0] = D_030032B8;
      new_var2[0]->r[a[0]] = ((u32 *) D_030001C4)[a[1]];
      break;

    case 2:
      new_var2[0] = D_030032B8;
      new_var2[0]->r[a[0]] = ((u32 *) D_030001C8)[a[1]];
      break;

    case 3:
      new_var2[0] = (new_var2[1] = D_030032B8);
      if (new_var2[0]->next)
    {
      new_var2[0]->r[a[0]] = new_var2[0]->next->r[a[1]];
    }
      break;

  }

}
