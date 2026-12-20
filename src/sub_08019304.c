#include "common.h"

extern int sub_08019358(int, int);
void sub_08019304(void)
{
  volatile u32 *base = (volatile u32 *) 0x030047DC;
  volatile u32 *p = (volatile u32 *) (0x0300530C + (base[11] * 124));
  int n = base[10];
  int new_var;
  while (n)
  {
    if ((p[0] & 1) == 0)
    {
      new_var = 4;
      p[4] = sub_08019358(p[11] << 12, *((volatile u32 *) (0x030047DC + new_var))) << 4;
    }
    n--;
    p = (volatile u32 *) (((volatile u8 *) p) + 124);
  }

}
