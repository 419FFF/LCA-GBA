#include "common.h"

struct LinkedActor { u8 unk0[0x125]; u8 events; };
struct ScriptActor {
    u8 unk0[0xA0]; struct LinkedActor *linkA; struct LinkedActor *linkB; u8 unkA8[0x3C]; u8 statePlayer[0x40]; u8 events;
};
struct LevelState { u8 unk0[0x1A]; u8 mode; };
struct EventArgs { u8 events; u8 state; };
extern struct LevelState *D_03000A18;
extern struct ScriptActor *D_030032B8;
extern void sub_080116A4(void *, u8);

// Script command: switches the actor to a new state when the awaited events have happened.
// Events of linked actors count too, except in mode 5, where the actor's own events must match exactly.
void sub_08007CBC(struct EventArgs *args) {
    struct EventArgs *exactArgs = args;
    if (D_03000A18->mode != 5) {
        if (D_030032B8->linkA != NULL)
            D_030032B8->events |= D_030032B8->linkA->events;
        if (D_030032B8->linkB != NULL)
            D_030032B8->events |= D_030032B8->linkB->events;
        if (D_030032B8->events & args->events)
            sub_080116A4(D_030032B8->statePlayer, args->state);
    } else {
        if (D_030032B8->events == exactArgs->events)
            sub_080116A4(D_030032B8->statePlayer, exactArgs->state);
    }
}
