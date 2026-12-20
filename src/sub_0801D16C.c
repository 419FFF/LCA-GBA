#include "common.h"

struct F
{
  s32 p0;
  s32 p4;
  s32 p8;
  s16 flags;
  s16 fd;
  s32 p10;
  s32 p14;
  s32 p18;
  u8 pad1[0x14];
  s32 p30;
  s32 p34;
  u8 pad2[0x0c];
  s32 p44;
  s32 p48;
  u8 pad3[0x08];
  struct R *r;
};
struct G
{
  struct G *next;
  s32 n;
  struct F *iobs;
};
struct R
{
  s32 err;
  u8 pad[0x34];
  s32 p38;
  u8 pad2[0x19c];
  struct G glue;
};
extern void sub_0801D200(struct R *);
extern struct G *sub_0801D13C(struct R *, s32);
struct F *sub_0801D16C(struct R *r)
{
  struct F *fp;
  struct G *g;
  s32 n;
  s32 z;
  if (!r->p38)
  {
    sub_0801D200(r);
  }
  g = &r->glue;
  goto start;
  next:
  g = g->next;

  start:
  fp = g->iobs;

 do { n = g->n; while ((--n) >= 0) { z = fp->flags; if (z == 0) { goto found; } fp++; } if (g->next != 0) { goto next; } g->next = sub_0801D13C(r, 4); if (g->next != 0) { goto next; } r->err = 12; return 0; found: fp->flags = 1; fp->p0 = z; fp->p8 = z; fp->p4 = z; fp->p10 = z; } while (0);
  fp->p14 = z;
  fp->p18 = z;
  fp->fd = -1;
  fp->p30 = z;
  fp->p34 = z;
  fp->p44 = z;
  fp->p48 = z;
  fp->r = r;
  return fp;
}
