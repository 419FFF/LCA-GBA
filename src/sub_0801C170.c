#include "common.h"

struct Re { u8 pad[0x38]; int init; };
struct F { u8 *p; int r; int w; s16 flags; s16 pad; u8 *base; int size; int lbf; u8 pad2[0x14]; void *ub; u8 pad3[0xC]; u8 ubuf[4]; u8 pad4[0x10]; struct Re *re; };
extern u32 D_03006844;
extern void sub_0801D200(struct Re *);
extern void sub_0801D260(struct Re *);
extern void sub_0801D7B8(struct F *);
int sub_0801C170(struct F *f)
{
  s32 t;
  if (f->re == 0) { f->re = (struct Re *) D_03006844; }
  if (f->re->init == 0) { sub_0801D200(f->re); }
  t = (s16) (f->flags & 8);
  if (t == 0)
  {
    if ((f->flags & 0x10) == 0) { return -1; }
    if (f->flags & 4)
    {
      if (f->ub)
      {
        if (f->ub != f->ubuf) { sub_0801D260(f->re); }
        f->ub = (void *) t;
      }
      { int mask = ~0x24; f->flags &= mask; }
      f->r = 0;
      f->p = f->base;
    }
    { s16 flag = 8; flag |= f->flags; f->flags = flag; }
  }
  if (f->base == 0) { sub_0801D7B8(f); }
  if (f->flags & 1) { f->w = 0; f->lbf = -f->size; }
  else { f->w = (f->flags & 2) ? (0) : (f->size); }
  return 0;
}
