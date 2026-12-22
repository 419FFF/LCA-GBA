#include "common.h"

/* newlib's __smakebuf: gives a stream its buffer. */
typedef struct { u8 p[0x3C]; void (*cleanup)(void); } Reent;
typedef struct {
  u8 *cur; u8 p4[8]; u16 flags; s16 fd; u8 *base; s32 size; u8 p18[0x10];
  s32 (*seek)(void); u8 p2C[0x17]; u8 nbuf[1]; u8 p44[8]; s32 blksize; u8 p50[4]; Reent *data;
} File;
extern s32 sub_0801EE14(Reent *, s32, void *);  /* _fstat_r */
extern s32 sub_0801D9F0(Reent *, s32);          /* _malloc_r */
extern s32 sub_0801EE60(s32);                   /* isatty */
extern void sub_0801D1E0(void);                 /* _cleanup_r */
/* FAKEMATCH: SETF(v, e) is fp->flags |= v (the complex part keeps the constant in a 16-bit register).
 * Every `>> 16` of a u16 value below is 0, and the do {} while (0) only steer register allocation. */
#define SETF(v, e) { __complex__ unsigned short k; __real__ k = (v); e = fp->flags; __real__ k |= e; fp->flags = __real__ k; }
void sub_0801D7B8(File *fp)
{
  s32 size, tty, m, z, u, p, t;
  __complex__ unsigned short h, w;
  s32 st[15];
  do {
    do {
      t = 2;
      u = fp->flags;
      t &= u;
    } while (0);
  } while (0);
  if (t)
    goto unbuf;
  if (fp->fd < 0 || (u = (u16)u >> 16, sub_0801EE14(fp->data, fp->fd + u, st)) < 0) {
    tty = 0;
    size = 0x400;
    SETF(0x800, __real__ w);
  } else {
    tty = 0;
    m = st[1] & 0xF000;
    if (m == 0x2000) tty = 1;
    size = 0x400;
    if (m == 0x8000 && fp->seek == (s32 (*)(void))0x0801E8A1) {
      u16 k;
      u32 zero = (u32)fp >> 16;
      zero >>= 16;
      k = size;
      size += zero;
      k |= fp->flags;
      fp->flags = k;
      fp->blksize = size;
    } else
      SETF(0x800, __real__ h);
  }
  p = sub_0801D9F0(fp->data, size);
  if (p == 0) {
    SETF(2, __real__ w);
unbuf:
    fp->base = fp->cur = fp->nbuf;
    fp->size = 1 + ((s32)__real__ w >> 16);
  } else {
    u = (s32)fp->data;
    ((Reent *)u)->cleanup = sub_0801D1E0;
    { u16 k = 0x80; z = 0; __real__ h = fp->flags; k |= __real__ h; fp->flags = k; }
    fp->base = fp->cur = (u8 *)p;
    fp->size = size;
    if (tty) {
      s32 d = fp->fd;
      u32 q = (u32)fp >> 31;
      q >>= 1;
      if (q)
        fp->size = q;
      if (sub_0801EE60(d + ((s32)__real__ h >> 16)))
        SETF(1, __real__ h);
    }
    do {
      do {
        z = (u16)z >> 16;
        if (z)
          fp->size = z;
      } while (0);
    } while (0);
  }
}
