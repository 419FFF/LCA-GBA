#include "common.h"

void sub_080193A4(void) {}
void sub_080193A8(void) {}
void sub_08019440(void) {}
extern int sub_08019358(int, int);
void sub_08019304(void) {
 volatile u32 *base = (volatile u32 *)0x030047DC;
 volatile u32 *p = (volatile u32 *)(0x0300530C + (base[11] * 124));
 int n = base[10];
 while (n != 0) {
  if ((p[0] & 1) == 0) p[4] = sub_08019358(p[11] << 12, base[1]) << 4;
  n--;
  p = (volatile u32 *)((char *)p + 0x7C);
 }
}
