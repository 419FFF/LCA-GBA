#include "common.h"

typedef struct { s32 x, y, z; } Vector;
typedef struct {
    u8 pad0[0x44];
    s32 velocityX;
    s32 velocityY;
    s32 velocityZ;
    u8 pad50[0x64 - 0x50];
    u32 flags;
    u8 pad68[0x70 - 0x68];
    s32 previousUpdate;
    u8 pad74[0x8C - 0x74];
    Vector *directions;
    u8 pad90[0xD8 - 0x90];
    void *update;
    u8 padDC[0x102 - 0xDC];
    u16 x102;
    u8 pad104[0x114 - 0x104];
    s16 x114;
    u8 pad116[0x126 - 0x116];
    u8 x126;
    u8 pad127;
    u8 x128;
    u8 pad129[0x130 - 0x129];
    u8 x130;
    u8 pad131[0x13D - 0x131];
    u8 character;
    u8 direction;                   /* one of 8 */
} Player;
typedef struct {
    u8 pad0[8];
    u32 x8;
    u8 pad0c[0x34 - 0xC];
    u16 x34;
} Game;
extern Player *D_03000A1C;
extern Game *D_03000A18;
extern void sub_08004924(void *, void *);       /* set update function */
extern void sub_08005E64(void);                 /* knocked back state */
extern void sub_0801835C(s32, s32, s32);        /* play sound */
extern f64 sub_08019B84(f64, f64);              /* double multiply */
extern s32 sub_0801A324(f64);                   /* double to int */

/* Knocks the player back and up, away from where they face, with a cry that depends on the character. */
void sub_0800694C(void) {
    Player *player = D_03000A1C;
    s8 dir = player->direction;
    Game *game = D_03000A18;
    u32 zero;
    s32 sound;
    if (game->x8 & 8) return;
    if ((player->flags & 0x2000000) && player->x114 != 0) return;
    zero = game->x34;
    if (zero != 0) return;
    if (player->update == sub_08005E64) return;
    dir = dir + 4;
    if (dir > 7) dir -= 8;
    player->velocityX = sub_0801A324(sub_08019B84(sub_08019B84((f64)player->directions[dir].x, 128.0), 0.00390625));
    player->velocityZ = sub_0801A324(sub_08019B84(sub_08019B84((f64)player->directions[dir].z, 128.0), 0.00390625));
    player->velocityY = -0x280;
    player->x126 = 2;
    player->previousUpdate = (s32)player->update;
    player->x128 = zero;
    player->x130 = zero;
    player->x102 = zero;
    sub_08004924(player, sub_08005E64);
    switch (player->character) {
    case 1:
        sound = 0x3C;
        goto call;
    case 2:
        sound = 0x3B;
        goto call;
    case 0:
    case 3:
        sound = 0x3A;
    call:
        sub_0801835C(sound, 0x3F, 0);
        break;
    case 4:
        sub_0801835C(0x3C, 0x3F, 0);
        break;
    }
}
