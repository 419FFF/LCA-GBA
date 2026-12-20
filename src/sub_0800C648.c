#include "common.h"

struct O { u8 pad[0x128]; u8 v; };
struct G { u8 pad0[0xDE]; u8 idx[0x32]; struct O *objs[1]; };
extern struct G *D_03000A18;
extern s16 D_03004334;
extern u8 D_08031490[][4];
void sub_0800C648(void)
{
    u8 counts[5];
    u16 i;
    counts[0] = counts[1] = counts[2] = counts[3] = counts[4] = 0;
    for (i = 0; i < D_03004334; i++) {
        D_03000A18->objs[i]->v = D_08031490[D_03000A18->idx[i]][counts[D_03000A18->idx[i]]];
        counts[D_03000A18->idx[i]]++;
    }
}
