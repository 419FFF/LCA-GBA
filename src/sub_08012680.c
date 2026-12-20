#include "common.h"

struct E
{
  u16 *p[4];
  u8 pad[0x34 - 16];
};
struct G
{
  u8 pad[0x17];
  u8 f17;
  u8 pad2[0x78 - 0x18];
  struct E e[1];
};
extern struct G *D_03000A18;
void sub_08012680(u8 a, u8 b, u8 c)
{
  u8 *base = (u8 *) D_03000A18->e[D_03000A18->f17].p[3];
  int new_var;
  s32 t = (a << 5) + 0xF;
  u16 *map = (u16 *) (base + (((t - (b >> 1)) * 2) - 0x42));
  u16 i;
  u16 j;
  for (i = 0; i < (c + 2); i++)
  {
    for (j = 0; j < (b + 2); j++)
    {
      if (i == 0)
      {
        if (j == 0)
        {
          map[0] = 0xE003;
        }
        else
          if (j == (b + 1))
        {
          map[(i * 32) + j] = 0xE403;
        }
        else
        {
          map[(i * 32) + j] = 0xE004;
        }
      }
      else
      {
        new_var = 32;
        if (i == (c + 1))
        {
          if (j == 0)
          {
            map[i * new_var] = 0xE803;
          }
          else
            if (j == (b + 1))
          {
            map[(i * 32) + j] = 0xEC03;
          }
          else
          {
            map[(i * 32) + j] = 0xE804;
          }
        }
        else
          if (j == 0)
        {
          map[i * 32] = 0xE406;
        }
        else
          if (j == (b + 1))
        {
          map[(i * 32) + j] = 0xE006;
        }
        else
        {
          map[(i * 32) + j] = 0xE020;
        }
      }
    }

  }

}
