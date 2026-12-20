#include "common.h"

extern volatile u8 *D_030032B8;
extern void sub_0800492C(void *, void (*)(void));
extern void sub_08003474(void *);
extern void sub_080063D0(void);
void sub_0800896C(void) {
 volatile u8 *p = D_030032B8;
 if (p[0x125] & 8) {
  *(u32 *)(p + 0x70) = *(u32 *)(p + 0xD0);
  *(u32 *)(p + 0x6C) = 0x2D;
  sub_0800492C((void *)p, sub_080063D0);
 } else {
  sub_08003474((void *)p);
 }
}
