#include "common.h"

struct A { u8 pad[0x34]; u16 f34; };
struct B { u8 pad[0x20]; s32 x; u8 pad2[4]; s32 y; };
struct R { s32 l; s32 t; s32 r; s32 b; };
extern struct A *D_03000A18;
extern struct B *D_03000A1C;
extern u8 *D_030032B8;
extern void sub_080116A4(void *, u32);
void sub_08008C88(u8 *a) {
 if (D_03000A18->f34 != 0) {
  sub_080116A4(D_030032B8 + 0xE4, a[0]);
 } else {
  struct B *e = D_03000A1C;
  struct R *r = *(struct R **)(D_030032B8 + 0xC4);
  s32 v;
  s32 w;
  v = e->x;
  if (v < r->l || v > r->r || (w = e->y) < r->t || w > r->b) {
   sub_080116A4(D_030032B8 + 0xE4, a[0]);
  }
 }
}
