#include "common.h"

typedef struct {
    u8 p0[0x20]; s32 x20; u8 p1[0x20]; s32 x44; u8 p2[0x28]; s32 x70;
    u8 p3[0x8C]; u16 h100; u8 p4[0xC]; s16 h10E; u8 p5[0x17]; u8 b127;
} Spr;
typedef struct { u8 p[0xC]; u32 flags; } Ctx;
extern Ctx *D_03000A18;
extern s32 *D_030001C4;
extern s32 D_03003E4C[];
extern s16 D_0801F058[];
void sub_08003474(Spr *);
void sub_0800431C(Spr *, s32, s32);
void sub_0800B198(Spr *s) {
    s32 v;
    if (D_03000A18->flags & 0x10) {
        s->x20 = -0x40;
        s->h10E = 0;
        return;
    }
    if (s->b127 != 0) sub_0800431C(s, s->x70, 0xF);
    v = D_030001C4[s->h100];
    if (v == 0) {
        if (s->h10E > -0x40) {
            s32 b = s->x44 + 0xD0;
            s->x20 = b - D_0801F058[s->h10E & 0xFF] / 8;
            s->h10E -= 5;
        } else {
            sub_08003474(s);
            D_03003E4C[s->h100 - 0x40] = v;
        }
    } else {
        if (s->h10E <= 0x7F) {
            s32 b = s->x44 + 0xD0;
            s->x20 = b - D_0801F058[s->h10E & 0xFF] / 8;
            s->h10E += 5;
        }
    }
}
