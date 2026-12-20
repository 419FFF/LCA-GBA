#include "common.h"

extern void sub_08003474(void *);
void sub_0800F76C(void) {
 u32 p;
 u32 n;
 p = *(u32 *)0x030032BC;
 while (p != 0) {
  u8 *x = (u8 *)p;
  if (x[0x125] & 4) sub_08003474(x);
  p = *(u32 *)(x + 0xAC);
 }
 *(u32 *)((*(u32 **)0x03000A18) + 2) &= ~0x40;
}
