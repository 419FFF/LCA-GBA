#include "common.h"

extern s32 sub_08019558(s32, s32);   /* signed divide */
extern s32 sub_080195D0(s32, s32);   /* unsigned modulo */
typedef struct { s32 x, y, z; } Vec3;
typedef struct { u8 pad0[4]; s32 timeLeft; u8 pad8[0x28]; s32 unk30; } LevelStatus;
typedef struct { u8 pad0[0x1A]; u8 state; u8 pad1B[8]; u8 frozen; u8 pad24[0x38]; Vec3 checkpoint; } Game;
typedef struct Player {
  u8 pad0[0x14]; Vec3 pos; Vec3 prevPos; u8 pad2C[0x9C - 0x2C];
  u8 *unk9C; u8 *unkA0; u8 *unkA4; u8 padA8[0xBC - 0xA8]; u8 *unkBC;
  u8 padC0[0x102 - 0xC0]; u16 unk102; u8 pad104[0x10C - 0x104]; u16 unk10C;
  u8 pad10E[0x118 - 0x10E]; u16 unk118; u8 pad11A[0x12F - 0x11A]; u8 unk12F; u8 unk130;
} Player;
extern void sub_0800D2B0(void *);
extern void sub_0800431C(void *, u16, s32);              /* set animation */
extern void sub_0800947C(void *, void *, void *, u8 *);
extern void sub_0800CF78(void);                          /* move the camera to the player and settle the level */
extern void sub_08002EEC(s32);
extern LevelStatus *D_030001C8;
extern Game *D_03000A18;
extern u32 D_030032B8;
/* Puts the player back at the last checkpoint. Outside the link game this first rounds the time left
 * down to ten seconds, and with 10 seconds or less it switches to game state 2 instead. */
void sub_0800CBF8(Player *player)
{
  u32 saved = D_030032B8;
  LevelStatus *status = D_030001C8;
  s32 time = status->timeLeft;
  s32 extraSeconds = sub_080195D0(sub_080195D0(sub_08019558(time, 60), 60), 10);
  Game *game = D_03000A18;
  u8 state = game->state;
  Game **gamePtr = &D_03000A18;
  if (state != 5)
  {
    status->timeLeft = time - extraSeconds * 60;
    if (status->timeLeft <= 600)
    {
      game->state = 2;
      return;
    }
  }
  (*gamePtr)->frozen = 1;
  player->pos = (*gamePtr)->checkpoint;
  player->prevPos = player->pos;
  player->unk130 = 0;
  player->unk102 = 0;
  sub_0800D2B0(player);
  player->unk12F = 1;
  player->unk118 = 1;
  D_030001C8->unk30 = 1;
  if (player->unkA4)
    *((u32 *) (player->unkA4 + 0xA0)) = 0;
  if (player->unkA0)
    *((u32 *) (player->unkA0 + 0xA4)) = 0;
  if (player->unk9C)
    sub_0800431C(player->unk9C, player->unk10C, 0);
  sub_0800947C(player, &player->prevPos, &player->pos, player->unkBC + 0x10);
  sub_0800CF78();
  (*gamePtr)->frozen = 0;
  sub_08002EEC(1);
  D_030032B8 = saved;
}
