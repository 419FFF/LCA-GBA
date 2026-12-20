#include "common.h"

extern u32 D_0300410C;
extern u32 sub_08000DC8(void);
extern void sub_08003474(void *);
void sub_08012EE4(u8 *o) {
 if (D_0300410C == 0x0300609C) {
  if (o[0x127] != 0) {
   u8 t;
   o[0x128] = 0xC;
   *(s32 *)(o + 4) = *(s32 *)(o + 0x24);
   t = sub_08000DC8();
   *(u16 *)(o + 0x100) = t;
  }
  *(s32 *)(o + 0x24) = *(s32 *)(o + 4);
  *(u16 *)(o + 0x100) = (*(u16 *)(o + 0x100) + 2) & 0xFF;
 } else {
  sub_08003474(o);
 }
}
