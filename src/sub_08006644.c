#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct {
    Vec3 pos; u8 pC[0x64 - 0xC]; u32 flags; u8 p68[0xC8 - 0x68]; Vec3 *spawnPoints; u8 pCC[0xE4 - 0xCC];
    u8 anim[0x106 - 0xE4]; u16 slot; u8 p108[0x118 - 0x108]; u16 unk118; u16 unk11A; u8 p11C[0x125 - 0x11C];
    u8 unk125; u8 p126[0x13D - 0x126]; u8 character; u8 state;
} Object;
typedef struct {
    u8 p0[0x1F]; u8 unk1F; u8 p20[0xDC - 0x20]; u8 playerCount; u8 pDD; u8 characters[0x100 - 0xDE];
    Vec3 *playerSpawns[4]; Object *players[4]; u8 p120[0x1B8 - 0x120]; Object *localPlayer;
} Game;
extern Object *D_030032B8;        /* current object */
extern Game *D_03000A18;          /* game state */
extern Object *D_03000A1C[];      /* players */
extern Object *D_030032D0;
extern s16 D_03004334[];          /* [0] player count, [1] local link player id */
extern Object *sub_08003528(Vec3 *);  /* create object */
extern s32 sub_0800493C(Object *, s32);  /* a character's animation */
extern void sub_080115E8(void *, s32);   /* set animation */
extern void sub_0800C648(void);          /* assign palettes */
extern void sub_08004924(Object *, void (*)(void));  /* set update callback */
extern void sub_08006390(void);

/* Spawns the level's playable characters at their spawn points, picks this console's one and creates one extra object. */
void sub_08006644(void)
{
    Object *saved = D_030032B8;
    Object *obj;
    u16 i;

    for (i = 0; i < D_03004334[0]; i++) {
        D_03000A1C[i] = D_030032B8 = obj = sub_08003528(&saved->spawnPoints[i]);
        obj->flags |= 0x400000;
        switch (D_03000A18->characters[i]) {
        case 0:
            sub_080115E8(obj->anim, sub_0800493C(obj, 1));
            obj->character = 0;
            break;
        case 1:
            sub_080115E8(obj->anim, sub_0800493C(obj, 3));
            obj->character = 1;
            break;
        case 2:
            sub_080115E8(obj->anim, sub_0800493C(obj, 2));
            obj->character = 2;
            break;
        case 3:
            sub_080115E8(obj->anim, sub_0800493C(obj, 0));
            obj->character = 3;
            break;
        case 4:
            sub_080115E8(obj->anim, sub_0800493C(obj, 4));
            obj->character = 4;
            break;
        }
        D_03000A18->playerSpawns[i] = &saved->spawnPoints[i];
        obj->pos = *D_03000A18->playerSpawns[i];
        obj->state = 4;
        obj->slot = i;
        obj->unk11A = 0;
        obj->unk118 = 1;
        D_03000A18->players[i] = obj;
        D_03000A18->playerCount++;
    }
    sub_0800C648();
    D_03000A18->unk1F = 0;
    D_030032B8 = saved;
    if (D_03004334[1] + 1 > D_03004334[0])
        D_03000A18->localPlayer = D_03000A1C[0];
    else
        D_03000A18->localPlayer = D_03000A1C[D_03004334[1]];
    D_030032D0 = obj = sub_08003528(&D_030032B8->spawnPoints[4]);
    obj->flags = (obj->flags & ~0x10000) | 0x400000;
    obj->unk125 = 8;
    sub_08004924(obj, sub_08006390);
}
