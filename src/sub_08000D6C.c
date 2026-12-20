#include "common.h"

typedef struct { u8 pad0[4]; u16 a; u16 b; } Ent;
typedef struct { u32 v; u8 pad[0x30]; } Slot;
typedef struct { u8 pad0[0x17]; u8 idx; u8 pad18[0x6C]; Slot slot[4]; u8 padx[0x164-0x84-4*0x34]; u32 cur; } Obj;
extern u8 D_03000A34[];
extern Obj *D_03000A18;
extern void sub_0801AE94(void *, int, int);
void sub_08000D6C(void) {
    u16 i;
    sub_0801AE94(D_03000A34, 0, 0x2854);
    for (i = 0; i < 10; i++) {
        Ent *e = (Ent *)(D_03000A34 + i * 8);
        e->b |= 0xFFFF;
        e->a |= 0xFFFF;
    }
    D_03000A18->cur = D_03000A18->slot[D_03000A18->idx].v;
}
