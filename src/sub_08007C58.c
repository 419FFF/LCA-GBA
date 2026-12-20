#include "common.h"

struct O { u8 pad[0x10A]; s16 v; u8 pad2[0x31]; u8 f; };
extern u8 *D_03000A18;
extern struct O *D_03000A1C;
extern u8 **D_030032B8;
void sub_08007C58(u8 *a) {
 u16 v = (a[1] << 8) | a[0];
 if (D_03000A18[0x1A] == 5) {
  struct O *t = *(struct O **)((u8 *)D_030032B8 + 0x90);
  if (t->f == 0) {
   t->v = 0x274;
  } else {
   t->v = 0x273;
  }
 } else {
  D_03000A1C->v = v;
 }
}
