#include "common.h"

struct O { u8 pad0[0x14]; s32 x; s32 y; u8 pad1C[4]; s32 sx; s32 sy; u8 pad28[0x1C]; s32 a; u8 pad48[0x28]; s32 b; };
struct G { u8 pad[0xC]; u32 flags; };
extern struct G *D_03000A18;
extern u8 D_03004002;
extern void sub_08003474(struct O *);

void sub_08011304(struct O *p)
{
    if (!(D_03000A18->flags & 0x10)) {
        sub_08003474(p);
    } else if (D_03004002) {
        p->x += (p->b - p->x) >> 3;
        p->sx = p->x >> 8;
        p->sy = p->y >> 8;
    } else {
        p->x += (p->a - p->x) >> 3;
        p->sx = p->x >> 8;
        p->sy = p->y >> 8;
    }
}
