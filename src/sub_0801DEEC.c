#include "common.h"

extern void *sub_0801ED84(void *, int, int);
void *sub_0801DEEC(u32 *a, u32 b)
{
  u32 *base;
  u32 *q;
  u32 mask;
  u32 *node;
  if (a[19] == 0)
  {
    a[19] = (u32) sub_0801ED84(a, 4, 16);
    if (a[19] == 0)
    {
      return 0;
    }
  }
  base = (u32 *) a[19];
  q = (u32 *) ((b << ((int) 2)) + ((u32) base));
  node = (u32 *) (*q);
  if (node)
  {
    *q = *node;
  }
  else
  {
    mask = 1 << b;
    node = sub_0801ED84(a, 1, (mask << 2) + 0x14);
    if (node == 0)
    {
      return 0;
    }
    node[1] = b;
    node[2] = mask;
  }
  node[4] = 0;
  node[3] = 0;
  return node;
}
