#include "common.h"

extern void sub_0801B098(void *, void *, void *);
typedef struct 
{
  u8 *p0;
  s32 p4;
  s32 p8;
  u16 pc;
  u16 pe;
  u8 *p10;
  s32 p14;
  u8 pad[0x3c];
  void *p54;
} Buf;
volatile unsigned short sub_0801AEE8(void *a, u8 *out, char *fmt, ...)
{
  Buf buf;
  char *f = fmt;
  buf.pc = 0x208;
  buf.p0 = out;
  buf.p10 = out;
  buf.p8 = 0x7FFFFFFF;
  buf.p14 = 0x7FFFFFFF;
  buf.p54 = a;
  sub_0801B098(&buf, f, (s32 *) ((&fmt) + 1));
  *buf.p0 = 0;
}
