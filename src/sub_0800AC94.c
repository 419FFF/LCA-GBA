#include "common.h"

struct G { u8 pad[0x17C]; s32 base; u8 pad2[0xC]; u32 *tbl; };
struct H { u8 pad[0x28]; u32 n; };
extern struct G *D_03000A18;
extern struct H D_03003D98;
extern void sub_0801AE34(void *, void *, u32);
extern s32 sub_0801AF64(void *, void *);
u32 sub_0800AC94(void *a) {
 u8 i;
 u8 buf[8];
 for (i = 0; i < D_03003D98.n + 1; i++) {
  sub_0801AE34(buf, (void *)(D_03000A18->base + D_03000A18->tbl[i] + 0x20), 8);
  if (sub_0801AF64(buf, a) == 0) return i;
 }
 return 0xFF;
}
