#include "common.h"

void *sub_0801AE94(void *m, int c, unsigned n) {
 char *s = (char *)m;
 unsigned t;
 if (n >= 4 && !((long)m & 3)) {
  unsigned long *aligned_addr = (unsigned long *)m;
  unsigned buffer;
  c &= 0xff;
  buffer = (c << 8) | c;
  buffer |= (buffer << 16);
  while (n >= 16) {
   *aligned_addr++ = buffer;
   *aligned_addr++ = buffer;
   *aligned_addr++ = buffer;
   *aligned_addr++ = buffer;
   n -= 16;
  }
  while (n >= 4) {
   *aligned_addr++ = buffer;
   n -= 4;
  }
  s = (char *)aligned_addr;
 }
 while (t = n, n--, t != 0) *s++ = (char)c;
 return m;
}
