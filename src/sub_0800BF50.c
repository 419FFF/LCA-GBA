#include "common.h"

typedef struct {
    s32 x;
    s32 y;
    u8 pad8[0x14 - 8];
    s32 targetX;
    s32 targetY;
    u8 pad1C[0x50 - 0x1C];
    s32 index;
    u8 pad54[0x100 - 0x54];
    u16 delay;
    u8 pad102[0x138 - 0x102];
    u8 flags;
} Sprite;
typedef struct { u8 pad[0xC]; u32 flags; } Screen;
extern vu16 D_03006554;
extern Screen *D_03000A18;
extern Sprite *sub_08003528(s32);
extern void sub_0800431C(Sprite *, s32, s32);
extern void sub_08004924(Sprite *, void *);
extern void sub_0800BDCC(void);

// Creates three sprites off screen that slide in from alternating sides, each starting a bit later.
void sub_0800BF50(void) {
    Sprite *sprite;
    if (D_03006554 != 0) {
        D_03000A18->flags |= 0x200;
    }
    sprite = sub_08003528(0);
    sprite->flags |= 4;
    sub_0800431C(sprite, 0x20D, 0);
    sub_08004924(sprite, sub_0800BDCC);
    sprite->x = 0xFFFF9C00;
    sprite->y = 0x4600;
    sprite->targetX = 0x7800;
    sprite->targetY = 0x4600;
    sprite->index = 0;
    sprite->delay = 0;
    sprite = sub_08003528(0);
    sprite->flags |= 4;
    sub_0800431C(sprite, 0x20E, 0);
    sub_08004924(sprite, sub_0800BDCC);
    sprite->x = 0x15400;
    sprite->y = 0x6400;
    sprite->targetX = 0x7800;
    sprite->targetY = 0x6400;
    sprite->index = 1;
    sprite->delay = 0xF;
    sprite = sub_08003528(0);
    sprite->flags |= 4;
    sub_0800431C(sprite, 0x20F, 0);
    sub_08004924(sprite, sub_0800BDCC);
    sprite->x = 0xFFFF9C00;
    sprite->y = 0x8200;
    sprite->targetX = 0x7800;
    sprite->targetY = 0x8200;
    sprite->index = 2;
    sprite->delay = 0x1E;
}
