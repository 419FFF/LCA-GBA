#include "common.h"

typedef struct {
    u8 pad[0x2C];
    s32 velX; s32 pad30; s32 velZ;
    u8 pad38[0xC];
    s32 launchX; s32 launchY; s32 launchZ;
    u8 pad50[0x14];
    u32 flags;
    u8 pad68[0xBE];
    s8 unk126;
} Actor;

#define ACTOR_FLAG_KEEP_VELOCITY 0x20000

extern Actor *D_030032B8;                    /* player */
extern u8 sub_08000DC8(void);                /* random byte */
extern void sub_08004924(Actor *, void *);   /* sets the update callback */
extern void sub_080065AC(void);

/* Launches the player upward in a random direction, scaled by the given strength. */
void sub_080070A0(u8 *strength) {
    u8 *strengthZ = strength;
    s32 random[3];
    s32 speed[3];
    random[0] = (sub_08000DC8() << 1) - 0xFE;
    random[1] = ~sub_08000DC8();
    random[2] = (sub_08000DC8() << 1) - 0xFE;
    speed[0] = random[0] * *strength / 256;
    speed[1] = random[1] * *strength / 256;
    speed[2] = random[2] * *strengthZ / 256;
    D_030032B8->velX = 0;
    D_030032B8->velZ = 0;
    D_030032B8->launchX = (speed[0] << 10) / 128;
    D_030032B8->launchY = (speed[1] << 10) / 32;
    D_030032B8->launchZ = (speed[2] << 10) / 128;
    if (D_030032B8->unk126 == 0) D_030032B8->unk126 = 1;
    sub_08004924(D_030032B8, sub_080065AC);
    D_030032B8->flags &= ~ACTOR_FLAG_KEEP_VELOCITY;
}
