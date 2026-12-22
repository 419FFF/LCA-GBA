#include "common.h"

typedef struct { u8 pad[0x78]; u32 varA; u32 varB; } ScriptObject;
typedef struct { u16 count; u16 pad; } ItemCount;
typedef struct {
    u8 pad0[8];
    u32 stateFlags;
    u32 flags;
    u8 pad[0x34-0x10];
    u16 messageBusy;
    u8 pad2[0x15C-0x36];
    u8 messageId;
    u8 pad3[0x1AC-0x15D];
    u32 messageText;
    u32 messageSpeaker;
} GameState;
typedef struct { u32 f0; u8 pad[0x13D-4]; u8 character; } Player;
extern GameState *D_03000A18;     /* game state */
extern Player *D_03000A1C;        /* player */
extern ScriptObject *D_030032B8;  /* object running the script */
extern ItemCount *D_030001C4;     /* count of each item */
extern u32 sub_08000410(u32, u32);              /* get text, with a number for it */
extern void sub_0800431C(Player *, u32, u32);   /* set sprite animation */

enum { NUMBER_IMMEDIATE, NUMBER_VAR_A, NUMBER_VAR_B, NUMBER_ITEM_COUNT };

/* Script command: opens the current message, filling in its number, and starts the player's matching animation. */
void sub_0800732C(u8 *command) {
    u8 messageId = D_03000A18->messageId;
    u32 number = 0;
    if (D_03000A18->messageBusy == 0) {
        switch (command[0]) {
        case NUMBER_IMMEDIATE: number = command[1]; break;
        case NUMBER_VAR_A: number = (u16)D_030032B8->varA; break;
        case NUMBER_VAR_B: number = (u16)D_030032B8->varB; break;
        case NUMBER_ITEM_COUNT: number = D_030001C4[command[1]].count; break;
        }
        D_03000A18->messageText = sub_08000410(messageId, number);
        D_03000A18->messageSpeaker = (u32)D_030032B8;
        D_03000A18->flags |= 8;
        if ((D_03000A18->stateFlags & 0x100) == 0) {
            switch (D_03000A1C->character) {
            case 0: sub_0800431C(D_03000A1C, 1, 15); break;
            case 1: sub_0800431C(D_03000A1C, 0x14, 15); break;
            case 2: sub_0800431C(D_03000A1C, 0x51, 15); break;
            case 3: sub_0800431C(D_03000A1C, 0x6D, 15); break;
            case 4: sub_0800431C(D_03000A1C, 0x78, 15); break;
            }
        }
    }
}
