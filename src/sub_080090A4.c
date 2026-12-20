#include "common.h"

extern u8 D_030005CC[], D_0801F594[];
extern u8 *D_030032B8;
extern void sub_0801AF24(void *, const char *, ...);
extern void sub_080006FC(void *, u32, u32, u32, u32);
void sub_080090A4(u8 *a) {
    sub_0801AF24(D_030005CC, (const char *)D_0801F594, ((struct {u8 pad[0x78]; u32 table[256];} *)D_030032B8)->table[a[0]]);
    sub_080006FC(D_030005CC, a[1], a[2], 14, 0);
}
