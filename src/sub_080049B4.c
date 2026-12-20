#include "common.h"

typedef struct LN
{
  u8 a[0xAC];
  struct LN *prev;
  struct LN *next;
  u8 b[0x77];
  u8 active;
} LN;
void sub_080049B4(LN *p)
{
  LN *r;
  LN *q;
  LN **pp;
  if (p->active)
  {
  r = p;
  q = r->next;
  r = (LN *) (((u8 *) r) + 0xB0);
  if (q != 0)
    q = (LN *) (((u8 *) q) + 0xAC);
  else
    q = (LN *) 0x030032BC;
  pp = &p->prev;
  *(LN **)q = *pp;
  r = *pp;
  if (r != 0)
    *((LN **) (((u8 *) r) + 0xB0)) = *(LN **)(((u8 *)p) + 0xB0);
  p->active = 0;
  (*((u16 *) 0x03003D1A))--;
  }
}
