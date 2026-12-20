#include "common.h"

typedef struct 
{
  s32 k;
  s32 v;
} Rec;
extern Rec *D_030032C8;
extern u16 D_03003D1E;
extern s32 sub_080193AC(s32, volatile int);
void sub_08003F30(void)
{
  Rec *r = D_030032C8;
  u16 *pc = &D_03003D1E;
  s32 gap = *pc;
  s32 sw;
  s32 n;
  Rec *a;
  Rec *b;
  u16 *new_var;
  new_var = pc;
  if (gap == 0)
  {
    return;
  }
  do
  {
    sw = 0;
    gap = sub_080193AC(gap << 8, 0x14D);
    if (gap <= 0)
    {
      gap = 1;
    }
    if (sw < ((*new_var) - gap))
    {
      n = (*new_var) - gap;
      b = r - (-gap);
      a = r;
      do
      {
        if (a->k > b->k)
        {
          Rec t = *a;
          *a = *b;
          *b = t;
          sw = 1;
        }
        a++;
        b++;
        n--;
      }
      while (n != 0);
    }
  }
  while ((gap > 1) || (sw == 1));
}
