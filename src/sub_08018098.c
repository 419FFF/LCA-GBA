#include "common.h"

typedef struct 
{
  u32 f0;
  u8 pad[0x3C];
  u8 *f40;
  u32 *f44;
} B;
extern B D_03005BC4;
extern u32 D_03005DD8;
extern u32 D_03005DDC;
extern u32 *sub_08019374(u32, u32);
void sub_08018098(u8 *a)
{
  u32 *dst;
  u32 *src;
  u32 i;
  B *state = &D_03005BC4;
  state->f40 = a;
  {
    u8 *data = a;
    if (state->f44)
    {
      sub_08019374((u32) state->f44, D_03005DDC);
    }
    {
      u32 *allocator = &D_03005DD8;
      i = data[2];
      dst = sub_08019374(i << 2, *allocator);
    }
    state->f44 = dst;
    src = (u32 *) (u32) data[3];
    src = (u32 *) (data + (((u32) src << 2) + 4));
    for (i = 0; i < data[2]; i++)
    {
      *(dst++) = (u32) src;
      src = (u32 *) (((u8 *) src) + ((((*src) + 0x7F) >> 2) << 2));
    }
  }
}
