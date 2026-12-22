#include "common.h"

typedef struct { s32 x, y; } Vec2;
typedef struct { s32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0xC]; s32 screenX; s32 screenY; u8 pad14[0x50]; u32 flags; u8 pad68[0xFE - 0x68]; u16 keys;
    u8 pad100[0x130 - 0x100]; u8 f130; u8 f131; u8 pad132[0x13E - 0x132]; s8 direction;
} Player;
typedef struct {
    u8 pad0[8]; u32 f8; u32 flags; u8 pad10[0xA]; u8 f1A; u8 pad1B[4]; u8 f1F; u8 pad20[4]; u8 f24; u8 pad25[0xF];
    u16 f34; u8 pad36[2]; Vec2 camera; u8 pad40[0x1B8 - 0x40]; Player *player;
} GameState;
typedef struct { u8 pad[0x10]; s32 width; s32 height; } Map; /* size in 8px tiles */
extern GameState *D_03000A18;
extern Map *D_03003D3C;
extern u8 D_03003FE4;       /* set while the player is looking around */
extern Vec2 D_03003FE8;     /* how far the camera leads ahead of the player */
extern u16 D_03006554;      /* nonzero disables looking around */
extern Vec3 D_080314A8[];   /* unit vector (8.8) for each of the 8 directions */

#define KEY_D_RIGHT 0x10
#define KEY_D_LEFT  0x20
#define KEY_D_UP    0x40
#define KEY_D_DOWN  0x80
#define KEY_D_ANY   0xF0
#define KEY_SHOULDER 0x300  /* R or L */
#define LOOK_DISTANCE 0x5000

/* Scrolls the camera toward the player, offset by L/R + D-pad looking or by a lead in the facing direction. */
void sub_0800D008(void)
{
    Vec3 maxSpeed;
    s32 target[2];
    Vec2 oldCamera;
    Vec2 offset;
    Vec2 step;
    s32 canLook = 1;
    Player *player = D_03000A18->player;
    oldCamera = D_03000A18->camera;
    if (player != 0 && !D_03000A18->f1F && !(player->flags & 0x1000))
    {
        maxSpeed.x = 3;
        maxSpeed.y = 2;
        target[0] = (player->screenX - D_03000A18->camera.x - 0x68) << 8;
        target[1] = (player->screenY - D_03000A18->camera.y - 0x32) << 8;
        if (D_03006554)
            canLook = 0;
        if ((player->keys & KEY_SHOULDER) && !D_03000A18->f34 && !D_03000A18->f24 && canLook)
        {
            if (player->keys & KEY_D_LEFT)
            {
                offset.x = LOOK_DISTANCE;
                offset.y = LOOK_DISTANCE;
                if (D_03000A18->f1A != 5)
                    player->direction = 7;
            }
            else if (player->keys & KEY_D_RIGHT)
            {
                offset.x = -LOOK_DISTANCE;
                offset.y = -LOOK_DISTANCE;
                if (D_03000A18->f1A != 5)
                    player->direction = 3;
            }
            else if (player->keys & KEY_D_UP)
            {
                offset.x = -LOOK_DISTANCE;
                offset.y = LOOK_DISTANCE;
                if (D_03000A18->f1A != 5)
                    player->direction = 1;
            }
            else if (player->keys & KEY_D_DOWN)
            {
                offset.x = LOOK_DISTANCE;
                offset.y = -LOOK_DISTANCE;
                if (D_03000A18->f1A != 5)
                    player->direction = 5;
            }
            else
            {
                offset.y = 0;
                offset.x = 0;
            }
            D_03003FE4 = 1;
        }
        else
        {
            D_03003FE4 = 0;
            if ((player->flags & 0x2000000) && (D_03000A18->flags & 0x200) && !(D_03000A18->f8 & 0x100) && !(player->flags & 0x80))
            {
                if (!player->f131 && !D_03000A18->f34 && (player->keys & KEY_D_ANY) && !player->f130 && !D_03000A18->f24)
                {
                    offset.x = D_080314A8[player->direction].x * D_03003FE8.x;
                    offset.y = D_080314A8[player->direction].y * D_03003FE8.y;
                    D_03003FE8.x += 2;
                    D_03003FE8.y += 1;
                    D_03003FE8.x = D_03003FE8.x > 0x46 ? 0x46 : D_03003FE8.x;
                    D_03003FE8.y = D_03003FE8.y > 0x32 ? 0x32 : D_03003FE8.y;
                }
                else
                {
                    D_03003FE8.x = 0;
                    D_03003FE8.y = 0;
                    offset.y = 0;
                    offset.x = 0;
                }
            }
            else
            {
                offset.y = 0;
                offset.x = 0;
            }
        }
        step.x = (target[0] - offset.x) >> 12;
        step.y = (target[1] - offset.y) >> 12;
        step.x = step.x > maxSpeed.x ? maxSpeed.x : (step.x < -maxSpeed.x ? -maxSpeed.x : step.x);
        /* sic: the lower clamp of y uses the x limit */
        step.y = step.y > maxSpeed.y ? maxSpeed.y : (step.y < -maxSpeed.y ? -maxSpeed.x : step.y);
        D_03000A18->camera.x += step.x;
        D_03000A18->camera.y += step.y;
        if ((u16)D_03000A18->camera.x >= (u32)((D_03003D3C->width - 0x20) * 8))
            D_03000A18->camera.x = oldCamera.x;
        if ((u16)D_03000A18->camera.y >= (u32)((D_03003D3C->height - 0x14) * 8))
            D_03000A18->camera.y = oldCamera.y;
    }
}
