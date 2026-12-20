#include "common.h"

typedef struct { char *a; int b; int c; short d; char *e; int f; int g[0x3c/4]; int h; } SF;
extern int D_03006844;
extern int sub_0801B098(void *, const char *, void *);
volatile unsigned int sub_0801AF24(char *out, const char *fmt, ...)
{
  SF s;
  const char *p = fmt;
  s.d = 0x208; s.a = out; s.e = out;
  s.c = 0x7FFFFFFF; s.f = 0x7FFFFFFF; s.h = D_03006844;
  sub_0801B098(&s, p, (&fmt) + 1);
  *s.a = 0;
}
