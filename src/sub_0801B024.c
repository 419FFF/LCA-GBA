#include "common.h"

struct F {
    u8 *p0; s32 p4; s32 p8;
    u16 flags; s16 fd;
    u8 *p10; s32 p14; s32 p18; s32 p1c; s32 p20; s32 p24;
    u8 pad[0x2c];
    s32 p54;
    u8 buf[0x400];
};
extern s32 sub_0801B098(struct F *, const char *, void *);
extern s32 sub_0801D070(struct F *);
s32 sub_0801B024(struct F *a, const char *format, void *args)
{
  struct F f;
  s32 r;
  s32 n;
  u32 u;
  struct F *p;
  f.p54 = a->p54;
  n = 3;
  f.flags = (-n) & (r = a->flags);
  f.fd = a->fd;
  f.p1c = a->p1c;
  f.p24 = a->p24;
  f.p0 = f.buf;
  f.p10 = f.buf;
  f.p8 = 0x400;
  f.p14 = 0x400;
  f.p18 = 0;
  r = sub_0801B098(&f, format, args);
  if ((r >= 0) && (sub_0801D070(p = &f) != 0))
    r = -1;
  p = &f;
  {
    s32 m = 0x40;
    u = p->flags;
    m &= u;
    if (m) {
      s32 k = 0x40;
      u = a->flags;
      k |= u;
      a->flags = k;
    }
  }
  return r;
}
