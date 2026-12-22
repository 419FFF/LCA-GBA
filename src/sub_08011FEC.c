#include "common.h"

typedef struct {
    u8 unk0[0x20];
    s32 x;
    s32 y;
    u8 unk28[0x128 - 0x28];
    u8 unk128;
    u8 unk129[0x138 - 0x129];
    u8 flags;
} Sprite;
typedef struct { s32 map; u8 unk4[0x30]; } MapSet;
typedef struct {
    u8 unk0[0x16];
    u8 frontMapSet;
    u8 backMapSet;
    u8 unk18[0x84 - 0x18];
    MapSet mapSets[1]; /* each entry's fourth background map */
    u8 unkB8[0x170 - 0xB8];
    s32 tiles;
} Game;
extern Sprite *sub_08003528(s32);                  /* create a sprite */
extern void sub_0800431C(Sprite *, s32, s32);      /* set sprite animation */
extern void sub_08004924(Sprite *, void *);        /* set sprite update callback */
extern void sub_08012660(void);                    /* sprite update that stops while paused */
extern void sub_08019350(s32 *, s32, s32);         /* CpuFastSet */
extern void sub_08000DFC(s32, s32);                /* load tiles and their palette */
extern Sprite *D_03004104, *D_03004108;
extern u16 D_03004100;
extern u8 D_03005EE8;
extern Game *D_03000A18;

/* Creates two sprites at (240, 240), clears one tilemap in both map sets and loads the tiles. */
void sub_08011FEC(void) {
    Sprite *sprite;
    s32 backFill, frontFill;
    sprite = sub_08003528(0);
    sprite->flags |= 4;
    sprite->unk128 = 12;
    sprite->y = 0xF0;
    sprite->x = 0xF0;
    sub_0800431C(sprite, 0x270, 0);
    sub_08004924(sprite, sub_08012660);
    D_03004104 = sprite;
    sprite = sub_08003528(0);
    sprite->flags |= 4;
    sprite->unk128 = 12;
    sprite->y = 0xF0;
    sprite->x = 0xF0;
    sub_0800431C(sprite, 0x271, 0);
    sub_08004924(sprite, sub_08012660);
    D_03004108 = sprite;
    backFill = 0;
    sub_08019350(&backFill, D_03000A18->mapSets[D_03000A18->backMapSet].map, 0x01000200);
    frontFill = 0;
    sub_08019350(&frontFill, D_03000A18->mapSets[D_03000A18->frontMapSet].map, 0x01000200);
    sub_08000DFC(D_03000A18->tiles, 0x080311F8);
    D_03004100 = 0xF;
    D_03005EE8 = 0;
}
