#include "common.h"

typedef struct {
    u8 pad[0x20];
    s32 x; s32 y;
    u8 pad28[0x1C];
    s32 shownX; s32 shownY;
    u8 pad4C[0x24];
    s32 animId;
    u8 pad74[0x8C];
    u16 type;
    u8 pad102[0xC];
    u16 unk10E;
    u8 pad110[0x17];
    u8 needsAnim;
} HudCounter;
typedef struct { u8 pad[0xC]; u32 flags; } GameState;

#define GAME_FLAG_HIDE_COUNTERS 0x10
#define COUNTER_NAME_TEXT 0x58
#define FIRST_COUNTER_TYPE 0x40

extern GameState *D_03000A18;       /* game state */
extern s32 *D_030001C4;             /* remaining count per object type */
extern u8 D_030005CC[];             /* text buffer */
extern u8 D_08030F98[];             /* "%s:%d" */
extern s32 D_03003E4C[];            /* per counter type, from FIRST_COUNTER_TYPE */
extern s32 sub_08000D58(s32);       /* gets a game string */
extern void sub_080006FC(void *, s32, s32, s32, s32); /* draws a string */
extern void sub_08003474(HudCounter *);      /* removes the object */
extern void sub_0800431C(HudCounter *, s32, s32); /* sets the animation */
extern void sub_0801AF24(void *, void *, s32, s32); /* sprintf */

/* Updates an on-screen "name:count" counter, removing it once the count reaches zero. */
void sub_0800B0C4(HudCounter *counter) {
    u32 hidden = D_03000A18->flags & GAME_FLAG_HIDE_COUNTERS;
    if (hidden != 0) {
        counter->x = -0x40;
        counter->unk10E = 0;
        return;
    }
    if (counter->needsAnim != 0) sub_0800431C(counter, counter->animId, 0xF);
    counter->x = counter->shownX;
    counter->y = counter->shownY;
    sub_0801AF24(D_030005CC, D_08030F98, sub_08000D58(COUNTER_NAME_TEXT), D_030001C4[counter->type]);
    sub_080006FC(D_030005CC, 3, (s16)(counter->y / 16), 0xF, hidden);
    if (D_030001C4[counter->type] == 0) {
        sub_08003474(counter);
        D_03003E4C[counter->type - FIRST_COUNTER_TYPE] = 0;
    }
}
