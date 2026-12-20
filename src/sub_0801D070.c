#include "common.h"

typedef struct F
{
  u8 *p;
  s32 r;
  s32 w;
  s16 flags;
  s16 file;
  u8 *base;
  s32 size;
  s32 pad18;
  s32 pad1C;
  s32 pad20;
  s32 pad24;
  u8 pad28[0x2C];
  struct R *reent;
} F;
typedef struct R
{
  u8 pad[0x38];
  s32 init;
} R;
extern R *D_03006844;
extern s32 sub_0801937C(s32, u8 *, s32, s32);
extern void sub_0801D200(R *);
extern s32 sub_0801D70C(R *, s32 (*)(F *));
s32 sub_0801D070(F *fp)
{
  u8 *p;
  s32 n;
  s32 fl;
  if (fp == 0)
  {
    return sub_0801D70C(D_03006844, sub_0801D070);
  }
  if (fp->reent == 0)
  {
    fp->reent = D_03006844;
  }
  if (fp->reent->init == 0)
  {
    sub_0801D200(fp->reent);
  }
  fl = fp->flags;
  if ((fl & 8) && ((p = fp->base) != 0))
  {
    n = ((s32) fp->p) - ((s32) p);
    fp->p = p;
    fp->w = (fl & 3) ? (0) : (fp->size);
    if (n > 0)
    {
      do
      {
        fl = sub_0801937C(fp->pad1C, p, n, fp->pad24);
        if (fl <= 0)
        {
          u16 m = 0x40;
          m |= fp->flags;
          fp->flags = m;
          return -1;
        }
        p += fl;
        n -= fl;
      }
      while (n > 0);
    }
  }
  return 0;
}
