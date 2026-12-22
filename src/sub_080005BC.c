#include "common.h"

extern u8 sub_08012640(u8 *);

s32 sub_080005BC(u8 *str)
{
  s16 x;
  s16 n;
  s16 i;

  x = 2;
  n = 0;
  while (*str != 0)
  {
    i = sub_08012640(str);
    if (x + i > 27)
      return 15 - (n >> 1);
    while (--i != -1)
    {
      str++;
      x++;
      n++;
    }
    if (*str != 0)
      str++;
    x++;
    n++;
  }
  return 15 - (n >> 1);
}
