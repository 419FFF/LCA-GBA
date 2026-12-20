#include "common.h"

typedef struct { u8 pad[0x34]; u16 unk34; } GA;
typedef struct { u8 pad[0x2A]; u8 unk2A; } GB;
typedef struct {
    u8 pad30[0x30]; s32 unk30;
    u8 pad34[0xA0 - 0x34]; s32 unkA0;
    u8 padA4[0x124 - 0xA4]; u8 unk124;
} N;
typedef struct {
    u8 pad0[0x44]; u8 unk44[0xC];
    u8 pad50[0x60 - 0x50]; s32 unk60;
    u8 pad64[0xA0 - 0x64];
    N *unkA0; N *unkA4;
    u8 padA8[0xD8 - 0xA8];
    s32 unkD8; s32 unkDC;
    u8 padE0[0x124 - 0xE0];
    u8 pad124; u8 unk125;
    u8 pad126[0x12F - 0x126]; u8 unk12F;
} O;
extern GA *D_03000A18;
extern GB *D_03003D38;
extern void sub_08002F44(s32);
extern u8 *sub_08003528(s32);
extern void sub_08004924(void *, void *);
extern void sub_0800CD24(void);
extern void sub_0801AE94(void *, s32, s32);
extern double sub_0801A2A8(s32);
extern double sub_08019B1C(double, double);
extern s32 sub_0801A324(double);

void sub_0800CB00(void *arg) {
#define o ((O *)arg)
    u16 z = D_03000A18->unk34;
    if (z != 0)
        return;
    {
        struct ActorFlags { u8 pad[0x138]; u8 flags; } *p;
        sub_08002F44(2);
        sub_0801AE94(o->unk44, 0, 12);
        {
        N *volatile *link = &o->unkA4;
        N *other = *link;
        if (other != 0) {
            other->unk30 = sub_0801A324(sub_08019B1C(sub_0801A2A8(other->unk30), 51.2));
            other->unkA0 = 0;
            (*link)->unk124 = 0;
            *link = 0;
        }
        }
        {
        N *volatile *link = &o->unkA0;
        N *other = *link;
        if (other != 0) {
            *(s32 *)((u8 *)other + 0xA4) = 0;
            (*link)->unk124 = 0;
            *link = 0;
        }
        }
        p = (void *)sub_08003528(0);
        p->flags |= 4;
        sub_08004924(p, sub_0800CD24);
        D_03000A18->unk34 = 1;
        o->unk125 = 0;
        {
        s32 *first = &o->unkD8;
        s32 *last = &o->unkDC;
        *last = 0;
        *first = 0;
        {
            u8 *q = *(u8 **)((u8 *)last - 0x40);
            if (q != 0 && D_03003D38->unk2A != 0 && o->unk12F != 0) {
                s32 t = o->unk60;
                if (t == 0)
                    *(s32 *)(q + 0xD0) = t;
            }
        }
        }
    }
#undef o
}
