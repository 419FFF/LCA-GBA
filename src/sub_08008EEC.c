#include "common.h"

inline u8 inline_fn(u8 *arg0)
{
  return arg0[4];
}

void sub_08008EEC(u8 *p)
{
  u8 *arg = p;
  u32 x = (((u32) arg[1]) << 8) | arg[0];
  int new_var;
  int new_var3;
  u32 **new_var2;
  u32 **new_var4;
  u32 y = (((u32) arg[3]) << 8) | arg[2];
  u32 *g;
  u32 *state;
  if (y)
  {
    ;
    state = g;
    new_var4 = (u32 **) 0x030032B8;
    if ((*((u32 **) 0x030032B8))[new_var = 0x5c / 4] == 0)
    {
      u32 t = sub_08000DC8();
      state = *new_var4;
      state[0x5c / 4] = (((u8) t) * y) >> 8;
    }
    g = *((u32 **) 0x030032B8);
    ;
    if (g[0xf4 / 4] >= (x + g[0x5c / 4]))
    {
      sub_080116A4(((u8 *) g) + 0xe4, inline_fn(arg));
      ;
      (*((u32 **) 0x030032B8))[0x5c / 4] = (new_var3 = 0);
    }
  }
  else
  {
    new_var = 0x030032B8;
    new_var2 = (u32 **) new_var;
    g = *new_var2;
    state = g;
    if (g[0xf4 / 4] >= x)
    {
      sub_080116A4(((u8 *) state) + 0xe4, inline_fn(arg));
    }
  }
}
