#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 x; s32 y;
    u8 pad2[0x28];
    s32 index;
    u8 pad3[0xE4];
    u8 flags;
    u8 pad4[5];
    u8 facing;
} Actor;
typedef struct { u8 pad[0x110]; Actor *icons[4]; } GameState;

#define MAX_ICONS 4
#define ICON_Y 0x50
#define ICON_SPACING_SHIFT 5 /* 32 pixels */

extern s16 D_03004334;          /* number of icons to show */
extern Actor *D_030042E0[];     /* icon actors */
extern GameState *D_03000A18;   /* game state */
extern s32 sub_08003528(s32);   /* spawns an actor */
extern void sub_08004924(Actor *, void *); /* sets the update callback */
extern void sub_080143AC(void);

/* Spawns the icon actors and lays out the first D_03004334 of them in a centred row. */
void sub_080145C0(void) {
    s32 y = ICON_Y;
    s32 countFixed = D_03004334 << 8;
    s32 countCopy = countFixed;
    s32 left = 0x88 - (countFixed / 16);
    u16 i;
    D_030042E0[0] = (Actor *)sub_08003528(0);
    D_030042E0[1] = (Actor *)sub_08003528(0);
    D_030042E0[2] = (Actor *)sub_08003528(0);
    D_030042E0[3] = (Actor *)sub_08003528(0);
    if (countCopy <= 0x7F) left -= 0x10;
    for (i = 0; i < D_03004334; i++) {
        sub_08004924(D_030042E0[i], sub_080143AC);
        D_030042E0[i]->index = i;
        D_030042E0[i]->x = (i << ICON_SPACING_SHIFT) + left;
        D_030042E0[i]->y = y;
        D_030042E0[i]->facing = 3;
        D_030042E0[i]->flags |= 4;
        D_03000A18->icons[i] = D_030042E0[i];
    }
}
