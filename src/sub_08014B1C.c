#include "common.h"

typedef struct Object {
    u8 pad0[0x20];
    s32 posX;
    s32 posY;
    u8 pad28[0x70 - 0x28];
    s32 index;
    u8 pad74[0x102 - 0x74];
    u16 animFrame;     /* 8.8 fixed point */
    u8 pad104[0x128 - 0x104];
    u8 unk128;
    u8 pad129[3];
    u8 frameCount;
    u8 pad12D[0x138 - 0x12D];
    u8 flags138;
} Object;
typedef struct {
    u8 pad0[0x13];
    u8 unk13;
    u8 pad14[0x36 - 0x14];
    u16 unk36;
    s32 cameraX;
    s32 cameraY;
    u8 pad40[0x1B8 - 0x40];
    s32 unk1B8;
} GameState;
extern s32 sub_08000DC8(void);             /* random byte */
extern Object *sub_08003528(s32);          /* spawn object */
extern void sub_0800431C(Object *, s32, s32); /* set animation */
extern void sub_08004924(Object *, void (*)(void)); /* set update callback */
extern void sub_08015310(void);
extern s32 sub_080195D0(u8, u8);           /* unsigned modulo */
extern s32 D_0300651C;
extern Object *D_030042F0[];
extern s32 *D_030001C4;
extern GameState *D_03000A18;
extern s16 D_030032B6;
extern u8 D_03006521;
extern u8 D_03006523;
extern u16 D_03006528;
extern u16 D_0300652A;
inline u8 inline_fn(s32 value, int divisor)
{
  return sub_080195D0(value, divisor);
}

/* Sets up a screen: a row of seven animated objects (each starting on a random frame),
   a row of five objects run by sub_08015310, and resets the camera and screen state. */
void sub_08014B1C(void) {
    u16 i;
    u16 x, index;
    u16 tableIdx;
    Object *obj;
    Object *item;
    GameState *game;
    tableIdx = 0x65;
    D_0300651C = 4;
    x = 8;
    for (i = 0; i <= 6; i++) {
        obj = sub_08003528(0);
        obj->posX = x;
        obj->posY = 0x80;
        sub_0800431C(obj, 0xBE, 0x1E);
        obj->unk128 = 0xC;
        obj->index = i;
        obj->animFrame = inline_fn(sub_08000DC8(), obj->frameCount) << 8;
        x += 0x20;
        obj->flags138 |= 4;
        D_030042F0[i] = obj;
    }
    index = 0;
    for (i = 0; i <= 4; i++) {
        item = sub_08003528(0);
        item->posX = i * 0x28 + 0x28;
        item->posY = 0x35;
        item->index = index++;
        sub_08004924(item, sub_08015310);
        item->unk128 = 0xD;
        item->flags138 |= 4;
    }
    for (i = 0; i <= 4; i++) {
        D_03006528 += D_030001C4[tableIdx];
        D_0300652A += D_030001C4[tableIdx + 1];
        tableIdx += 2;
    }
    D_030032B6 = 0;
    game = D_03000A18;
    game->cameraY = 0;
    game->cameraX = 0;
    game->unk1B8 = 0;
    game->unk13 = 0xF;
    D_03000A18->unk36 = 0;
    D_03006523 = 0;
    D_03006521 = 0;
}
