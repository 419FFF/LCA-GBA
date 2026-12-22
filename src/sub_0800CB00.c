#include "common.h"

typedef struct { u8 pad[0x34]; u16 trapTimer; } GameState;
typedef struct { u8 pad[0x2A]; u8 unk2A; } GB;
typedef struct {
    u8 pad30[0x30]; s32 unk30;
    u8 pad34[0xA0 - 0x34]; s32 unkA0;
    u8 padA4[0x124 - 0xA4]; u8 isLinked;
} LinkedObject;
typedef struct {
    u8 pad0[0x44]; u8 velocity[0xC];
    u8 pad50[0x60 - 0x50]; s32 unk60;
    u8 pad64[0xA0 - 0x64];
    LinkedObject *linkA0; LinkedObject *linkA4;
    u8 padA8[0xD8 - 0xA8];
    s32 unkD8; s32 unkDC;
    u8 padE0[0x124 - 0xE0];
    u8 pad124; u8 unk125;
    u8 pad126[0x12F - 0x126]; u8 unk12F;
} Player;
extern GameState *D_03000A18;
extern GB *D_03003D38;
extern void sub_08002F44(s32);             /* play sound effect */
extern u8 *sub_08003528(s32);              /* spawn object at a position */
extern void sub_08004924(void *, void *);  /* set update callback */
extern void sub_0800CD24(void);            /* update of the trapping object */
extern void sub_0801AE94(void *, s32, s32); /* memset */
extern double sub_0801A2A8(s32);           /* int to double */
extern double sub_08019B1C(double, double); /* double multiply */
extern s32 sub_0801A324(double);           /* double to int */

/* Traps the player: stops them, drops linked objects and spawns the object that holds them until released. */
void sub_0800CB00(void *arg) {
#define player ((Player *)arg)
    u16 timer = D_03000A18->trapTimer;
    if (timer != 0)
        return;
    {
        struct ActorFlags { u8 pad[0x138]; u8 flags; } *trap;
        sub_08002F44(2);
        sub_0801AE94(player->velocity, 0, 12);
        {
        LinkedObject *volatile *link = &player->linkA4;
        LinkedObject *other = *link;
        if (other != 0) {
            other->unk30 = sub_0801A324(sub_08019B1C(sub_0801A2A8(other->unk30), 51.2));
            other->unkA0 = 0;
            (*link)->isLinked = 0;
            *link = 0;
        }
        }
        {
        LinkedObject *volatile *link = &player->linkA0;
        LinkedObject *other = *link;
        if (other != 0) {
            *(s32 *)((u8 *)other + 0xA4) = 0;
            (*link)->isLinked = 0;
            *link = 0;
        }
        }
        trap = (void *)sub_08003528(0);
        trap->flags |= 4;
        sub_08004924(trap, sub_0800CD24);
        D_03000A18->trapTimer = 1;
        player->unk125 = 0;
        {
        s32 *first = &player->unkD8;
        s32 *last = &player->unkDC;
        *last = 0;
        *first = 0;
        {
            u8 *attached = *(u8 **)((u8 *)last - 0x40);
            if (attached != 0 && D_03003D38->unk2A != 0 && player->unk12F != 0) {
                s32 value = player->unk60;
                if (value == 0)
                    *(s32 *)(attached + 0xD0) = value;
            }
        }
        }
    }
#undef player
}
