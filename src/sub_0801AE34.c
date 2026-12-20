#include "common.h"

void *sub_0801AE34(void *dst0, const void *src0, unsigned len) {
 char *dst = dst0;
 const char *src = src0;
 if (len >= 16 && !(((long)src | (long)dst) & 3)) {
  long *ad = (long *)dst0;
  while (len >= 16) {
   *ad++ = *(long *)src; src += 4;
   *ad++ = *(long *)src; src += 4;
   *ad++ = *(long *)src; src += 4;
   *ad++ = *(long *)src; src += 4;
   len -= 16;
  }
  while (len >= 4) {
   *ad++ = *(long *)src; src += 4;
   len -= 4;
  }
  dst = (char *)ad;
 }
 while (len--) *dst++ = *src++;
 return dst0;
}
