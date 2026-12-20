#include "common.h"

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    s32 unk24;
    u8 pad28[0x128 - 0x28];
    u8 unk128;
    u8 pad129[0x138 - 0x129];
    u8 unk138;
} Spr;
typedef struct { s32 v; u8 pad[0x30]; } Ent;
typedef struct {
    u8 pad0[0x16];
    u8 unk16;
    u8 unk17;
    u8 pad18[0x84 - 0x18];
    Ent e[1];
    u8 pad_[0x170 - 0xB8];
    s32 unk170;
} Big;
extern Spr *sub_08003528(s32);
extern void sub_0800431C(Spr *, s32, s32);
extern void sub_08004924(Spr *, void *);
extern void sub_08012660(void);
extern void sub_08019350(s32 *, s32, s32);
extern void sub_08000DFC(s32, s32);
extern Spr *D_03004104, *D_03004108;
extern u16 D_03004100;
extern u8 D_03005EE8;
extern Big *D_03000A18;

void sub_08011FEC(void) {
    Spr *s;
    s32 a, b;
    s = sub_08003528(0);
    s->unk138 |= 4;
    s->unk128 = 12;
    s->unk24 = 0xF0;
    s->unk20 = 0xF0;
    sub_0800431C(s, 0x270, 0);
    sub_08004924(s, sub_08012660);
    D_03004104 = s;
    s = sub_08003528(0);
    s->unk138 |= 4;
    s->unk128 = 12;
    s->unk24 = 0xF0;
    s->unk20 = 0xF0;
    sub_0800431C(s, 0x271, 0);
    sub_08004924(s, sub_08012660);
    D_03004108 = s;
    a = 0;
    sub_08019350(&a, D_03000A18->e[D_03000A18->unk17].v, 0x01000200);
    b = 0;
    sub_08019350(&b, D_03000A18->e[D_03000A18->unk16].v, 0x01000200);
    sub_08000DFC(D_03000A18->unk170, 0x080311F8);
    D_03004100 = 0xF;
    D_03005EE8 = 0;
}
