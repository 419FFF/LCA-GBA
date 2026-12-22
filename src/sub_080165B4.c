#include "common.h"

struct Pkt { u8 id; u8 flags; u16 check; u16 data[6]; };
struct S { u8 isParent; u8 p1; u8 c0; u8 c1; u8 p4[4]; u8 g; u8 p9[2]; u8 i; u8 pC[8]; s32 n; u8 p18[0x10]; struct Pkt *buf; };
extern struct S D_030044CC;
extern void sub_08019354(void *, void *, u32);

void sub_080165B4(void *src)
{
    u32 sum = 0;
    u32 i;

    D_030044CC.buf->id = D_030044CC.i;
    D_030044CC.buf->flags = D_030044CC.c0 ^ D_030044CC.c1;
    D_030044CC.buf->check = 0;
    sub_08019354(src, D_030044CC.buf->data, 0x04000003);
    for (i = 0; i < 8; i++)
        sum += ((u16 *)D_030044CC.buf)[i];
    D_030044CC.buf->check = ~sum - 10;
    if (D_030044CC.isParent)
        *(vu16 *)0x0400010E = 0;
    D_030044CC.n = -1;
    if (D_030044CC.isParent && D_030044CC.g)
        *(vu16 *)0x0400010E = 0xC0;
}
