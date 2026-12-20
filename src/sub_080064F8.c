#include "common.h"

void sub_080064F8(volatile u16 *p)
{
  u16 a;
  u16 b;
  char *new_var;
  char *new_var2;
  volatile u16 *x;
  volatile u16 *y;
  x = (volatile u16 *) (((char *) p) + 0x110);
  new_var2 = (char *) x;
  new_var = new_var2 + 4;
  y = (volatile u16 *) new_var;
  ;
  ;
  *x = ((*y) + (*x)) & 255;
}

extern void sub_080051E4(void *, void *);
extern void sub_08005364(void *, void *);
void sub_080064B8(volatile u32 *p);
void sub_0800645C(s32 *p);
void sub_08006404(s32 *p);
