#include "common.h"

typedef struct { s32 x, y; } Vec2;
typedef struct { s32 x, y, z; } Vec3;
typedef struct {
    u8 pad0[0xC]; s32 x; s32 y; u8 pad14[0x50]; u32 flags; u8 pad68[0xFE - 0x68]; u16 keys;
    u8 pad100[0x130 - 0x100]; u8 f130; u8 f131; u8 pad132[0x13E - 0x132]; s8 dir;
} Player;
typedef struct {
    u8 pad0[8]; u32 f8; u32 fC; u8 pad10[0xA]; u8 f1A; u8 pad1B[4]; u8 f1F; u8 pad20[4]; u8 f24; u8 pad25[0xF];
    u16 f34; u8 pad36[2]; Vec2 cam; u8 pad40[0x1B8 - 0x40]; Player *player;
} Game;
typedef struct { u8 pad[0x10]; s32 w; s32 h; } Map;
extern Game *D_03000A18;
extern Map *D_03003D3C;
extern u8 D_03003FE4;
extern Vec2 D_03003FE8;
extern u16 D_03006554;
extern Vec3 D_080314A8[];

void sub_0800D008(void)
{
    Vec3 max;
    s32 target[2];
    Vec2 old;
    Vec2 off;
    Vec2 d;
    s32 ok = 1;
    Player *p = D_03000A18->player;
    old = D_03000A18->cam;
    if (p != 0 && !D_03000A18->f1F && !(p->flags & 0x1000))
    {
        max.x = 3;
        max.y = 2;
        target[0] = (p->x - D_03000A18->cam.x - 0x68) << 8;
        target[1] = (p->y - D_03000A18->cam.y - 0x32) << 8;
        if (D_03006554)
            ok = 0;
        if ((p->keys & 0x300) && !D_03000A18->f34 && !D_03000A18->f24 && ok)
        {
            if (p->keys & 0x20)
            {
                off.x = 0x5000;
                off.y = 0x5000;
                if (D_03000A18->f1A != 5)
                    p->dir = 7;
            }
            else if (p->keys & 0x10)
            {
                off.x = -0x5000;
                off.y = -0x5000;
                if (D_03000A18->f1A != 5)
                    p->dir = 3;
            }
            else if (p->keys & 0x40)
            {
                off.x = -0x5000;
                off.y = 0x5000;
                if (D_03000A18->f1A != 5)
                    p->dir = 1;
            }
            else if (p->keys & 0x80)
            {
                off.x = 0x5000;
                off.y = -0x5000;
                if (D_03000A18->f1A != 5)
                    p->dir = 5;
            }
            else
            {
                off.y = 0;
                off.x = 0;
            }
            D_03003FE4 = 1;
        }
        else
        {
            D_03003FE4 = 0;
            if ((p->flags & 0x2000000) && (D_03000A18->fC & 0x200) && !(D_03000A18->f8 & 0x100) && !(p->flags & 0x80))
            {
                if (!p->f131 && !D_03000A18->f34 && (p->keys & 0xF0) && !p->f130 && !D_03000A18->f24)
                {
                    off.x = D_080314A8[p->dir].x * D_03003FE8.x;
                    off.y = D_080314A8[p->dir].y * D_03003FE8.y;
                    D_03003FE8.x += 2;
                    D_03003FE8.y += 1;
                    D_03003FE8.x = D_03003FE8.x > 0x46 ? 0x46 : D_03003FE8.x;
                    D_03003FE8.y = D_03003FE8.y > 0x32 ? 0x32 : D_03003FE8.y;
                }
                else
                {
                    D_03003FE8.x = 0;
                    D_03003FE8.y = 0;
                    off.y = 0;
                    off.x = 0;
                }
            }
            else
            {
                off.y = 0;
                off.x = 0;
            }
        }
        d.x = (target[0] - off.x) >> 12;
        d.y = (target[1] - off.y) >> 12;
        d.x = d.x > max.x ? max.x : (d.x < -max.x ? -max.x : d.x);
        d.y = d.y > max.y ? max.y : (d.y < -max.y ? -max.x : d.y);
        D_03000A18->cam.x += d.x;
        D_03000A18->cam.y += d.y;
        if ((u16)D_03000A18->cam.x >= (u32)((D_03003D3C->w - 0x20) * 8))
            D_03000A18->cam.x = old.x;
        if ((u16)D_03000A18->cam.y >= (u32)((D_03003D3C->h - 0x14) * 8))
            D_03000A18->cam.y = old.y;
    }
}
