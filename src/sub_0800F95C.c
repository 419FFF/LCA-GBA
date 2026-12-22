#include "common.h"

typedef struct {
    u8 p0[0x14]; s32 x; s32 y; u8 p1[0x28]; s32 hiddenX; u8 p2[0x28]; s32 shownX;
    u8 p3[0xB4]; u8 palette; u8 p4[0xF]; u8 flags;
} Sprite; /* positions are 24.8 fixed point */
typedef struct { u8 p[0x15]; u8 world; } Level;
extern Level *D_03000A18; /* current level */
extern u8 D_0803156E[];   /* palette per world */
extern u16 D_08031572[];  /* animation per world */
Sprite *sub_08003528(s32);                  /* allocates a sprite */
void sub_0800431C(Sprite *, u16, s32);      /* sets animation and speed */
void sub_08004924(Sprite *, void *);        /* sets the update callback */
void sub_08011304(void);                    /* slides the sprite between hiddenX and shownX */

/* Creates three pairs of icons that wait off both sides of the screen and slide in towards each other. */
void sub_0800F95C(void) {
    u8 palette = D_0803156E[D_03000A18->world];
    u16 animId = D_08031572[D_03000A18->world];
    s32 x = -0x6000;
    u16 i = 0;
    do {
        Sprite *sprite = sub_08003528(0);
        s32 offset;
        sprite->hiddenX = x;
        sprite->x = x;
        sprite->y = 0x4800;
        offset = i << 5;
        sprite->shownX = (offset + 0x26) << 8;
        sprite->flags |= 4;
        x += 0x2000;
        sprite->palette = palette;
        sub_0800431C(sprite, animId, 0x19);
        sub_08004924(sprite, sub_08011304);
        sprite = sub_08003528(0);
        sprite->hiddenX = 0x11000 - x;
        sprite->x = 0x11000 - x;
        sprite->y = 0x4800;
        sprite->shownX = (0xCA - offset) << 8;
        sprite->flags |= 4;
        sprite->palette = palette;
        sub_0800431C(sprite, animId, 0x19);
        sub_08004924(sprite, sub_08011304);
        i++;
    } while (i <= 2);
}
