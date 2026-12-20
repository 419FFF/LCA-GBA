#include "common.h"

typedef struct {
    u8 p0[0x14]; s32 x14; s32 x18; u8 p1[0x28]; s32 x44; u8 p2[0x28]; s32 x70;
    u8 p3[0xB4]; u8 b128; u8 p4[0xF]; u8 b138; 
} Spr;
typedef struct { u8 p[0x15]; u8 idx; } Ctx;
extern Ctx *D_03000A18;
extern u8 D_0803156E[];
extern u16 D_08031572[];
Spr *sub_08003528(s32);
void sub_0800431C(Spr *, u16, s32);
void sub_08004924(Spr *, void *);
void sub_08011304(void);
void sub_0800F95C(void) {
    u8 t9 = D_0803156E[D_03000A18->idx];
    u16 t8 = D_08031572[D_03000A18->idx];
    s32 x = -0x6000;
    u16 i = 0;
    do {
        Spr *s = sub_08003528(0);
        s32 y;
        s->x44 = x;
        s->x14 = x;
        s->x18 = 0x4800;
        y = i << 5;
        s->x70 = (y + 0x26) << 8;
        s->b138 |= 4;
        x += 0x2000;
        s->b128 = t9;
        sub_0800431C(s, t8, 0x19);
        sub_08004924(s, sub_08011304);
        s = sub_08003528(0);
        s->x44 = 0x11000 - x;
        s->x14 = 0x11000 - x;
        s->x18 = 0x4800;
        s->x70 = (0xCA - y) << 8;
        s->b138 |= 4;
        s->b128 = t9;
        sub_0800431C(s, t8, 0x19);
        sub_08004924(s, sub_08011304);
        i++;
    } while (i <= 2);
}
