#include "common.h"

extern u32 sub_08000DC8(void);
extern void sub_0801835C(s32, s32, s32);
typedef struct { u8 p[0x1A]; u8 mode; u8 p2[0x34-0x1B]; u16 f34; } SB;
typedef struct { u8 p[0xFE]; u16 keys; u8 p2[0x12F-0x100]; u8 f12f; u8 p3; u8 f131; } SC;
typedef struct { u8 p[0x2C]; s32 velX, velY, velZ; u8 p2[0x64-0x38]; u32 flags; u8 p3[0x11A-0x68]; s16 f11a; u8 p4[0x13D-0x11C]; u8 type; } Actor;
extern SB *D_03000A18;
extern SC *D_030032B8;
extern SC *D_03000A1C;
extern u16 D_030009CE;
extern u32 D_030009D8;
extern u8 D_03003FE4;

static inline u32 Random4(void) {
    u32 v = sub_08000DC8();
    v <<= 24;
    return (0x03000000 & v) >> 24;
}

static inline void TryStepSound(u32 intervalMask) {
    if (!(D_030009D8 & intervalMask))
        sub_0801835C(Random4() + 9, 0x3F, 0);
}

// While the actor is walked with the D-pad, plays one of four footstep sounds every 8 or 16 frames.
void sub_0800C888(Actor *actor) {
    s32 intervalMask;
    if (actor->flags & 0x80) return;
    if (actor->f11a != 0) return;
    if (actor->type == 1 || actor->type == 4) intervalMask = 7; else intervalMask = 15;
    {
        SB *b = D_03000A18;
        if (b->mode == 5) {
            SC *c = D_030032B8;
            u16 keys;
            u32 t;
            do { do { keys = c->keys; t = 0xF0; t &= keys; } while (0); } while (0);
            if (!t) return;
            if (c->f12f == 0 || c->f131 != 0) return;
            do { do { t = 0x300; t &= keys; } while (0); } while (0);
            if (t) return;
            TryStepSound(intervalMask);
        } else {
            u16 held = D_030009CE;
            u32 dpad = 0xF0;
            dpad &= held;
            if (dpad) {
                SC *c = D_03000A1C;
                if (c->f12f != 0 && c->f131 == 0 && D_03003FE4 == 0 && b->f34 == 0
                    && (actor->velX != 0 || actor->velY != 0 || actor->velZ != 0)) {
                    TryStepSound(intervalMask);
                }
            }
        }
    }
}
