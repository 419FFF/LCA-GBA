#include "common.h"

/* Standard I/O FILE object (newlib-compatible layout). */
typedef struct File {
    u8 *p;              /* 0x00: next write position */
    s32 r;              /* 0x04: read count */
    s32 w;              /* 0x08: write count */
    s16 flags;          /* 0x0C: 8 = write mode, 3 = line/unbuffered, 0x40 = error */
    s16 file;           /* 0x0E */
    u8 *base;           /* 0x10: buffer base */
    s32 size;           /* 0x14: buffer size */
    s32 lbfsize;        /* 0x18 */
    void *cookie;       /* 0x1C */
    void *read;         /* 0x20 */
    s32 (*write)(void *, const u8 *, s32); /* 0x24 */
    u8 pad28[0x2C];     /* 0x28..0x53 */
    struct Reent *reent;/* 0x54 */
} File;

typedef struct Reent {
    u8 pad[0x38];
    s32 init;           /* 0x38: non-zero once the standard streams are initialised */
} Reent;

extern Reent *D_03006844; /* global reent state owning the FILEs */
extern s32 sub_0801937C(void *cookie, u8 *buf, s32 len, s32 (*writeFn)(void *, const u8 *, s32)); /* call_via_r3 */
extern void sub_0801D200(Reent *);               /* __sinit: initialise the standard FILEs */
extern s32 sub_0801D70C(Reent *, s32 (*)(File *)); /* fwalk: call cb on each open FILE */

/* fflush: flush fp's pending write buffer through its write callback; when
 * fp is NULL, flush every FILE in the global reent's list. */
s32 sub_0801D070(File *fp)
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
        fl = sub_0801937C(fp->cookie, p, n, fp->write);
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
