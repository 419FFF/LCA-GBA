#include "common.h"

typedef struct 
{
  u8 pad0[0x0C];
  u16 flags;
  s16 index;
  u8 pad10[0x44];
  s32 handle;
} Obj;
extern void sub_0801EE68(s32, s16, s32, s32);
extern s32 sub_0801ED54(s32, s16, s32, s32);
s32 sub_0801E860(Obj *a, s32 b, s32 c)
{
  u32 mask = 0x100;
  int new_var;
  if (0x100 & a->flags)
  {
    sub_0801EE68(a->handle, a->index, 0, 2);
  }
  new_var = ~0x1000;
  mask = new_var;
  new_var = mask & a->flags;
  a->flags = new_var;
  return sub_0801ED54(a->handle, a->index, b, c);
}
