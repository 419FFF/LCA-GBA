#include "common.h"

struct Player { u8 p[0xFC]; u16 newKeys; u16 heldKeys; };
extern struct Player *D_030042E0[];
extern u16 D_03004634[], D_0300463C[];   /* each link player's keys */
extern s16 D_03004334[];                 /* [0] player count, [1] local link player id (0 = host) */
extern u8 D_030005CC[];                  /* text buffer */
extern u8 D_08033CF4[];                  /* "%s" */
extern u8 D_0300434A;                    /* selected menu entry */
extern u32 D_03006530[];
extern u8 *D_03000A18;                   /* game state */
extern s32 sub_08000D58(s32);            /* get localized string */
extern void sub_0801AF24(void *, void *, ...); /* sprintf */
extern void sub_080006FC(void *, s32, s32, s32, s32); /* draw text */
extern u8 sub_0800AC94(u32);
extern void sub_0800AC2C(u8, u8 *);      /* read a level's name */

#define GAME_LEVEL_NAME (D_03000A18 + 0x136)
#define GAME_LANGUAGE   (*(s8 *)(D_03000A18 + 0x12C))

/* Link play level select: passes on each player's keys and draws the host's or a guest's text with the chosen level. */
void sub_0801468C(void) {
    s32 lineOffset = 0;
    u16 i;
    s16 playerId;
    s16 hostId;
    for (i = 0; (s32)i < D_03004334[0]; i++) {
        D_030042E0[i]->newKeys = D_03004634[i];
        D_030042E0[i]->heldKeys = D_0300463C[i];
    }
    playerId = D_03004334[1];
    if (playerId == 0) {
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0xE));
        sub_080006FC(D_030005CC, -1, 0, 0xE, playerId);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0xF));
        sub_080006FC(D_030005CC, -1, 1, 0xE, playerId);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x10));
        sub_080006FC(D_030005CC, -1, 2, 0xE, playerId);
    } else {
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x60));
        sub_080006FC(D_030005CC, -1, 1, 0xE, 0);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x61));
        sub_080006FC(D_030005CC, -1, 2, 0xE, 0);
        sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x62));
        sub_080006FC(D_030005CC, -1, 3, 0xE, 0);
    }
    sub_0800AC2C(sub_0800AC94(D_03006530[D_0300434A]), GAME_LEVEL_NAME);
    if (GAME_LANGUAGE == 0) {
        hostId = D_03004334[1];
        if (hostId == 0) {
            lineOffset = 2;
            sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x63));
            sub_080006FC(D_030005CC, -1, 0x11, 0xE, hostId);
        }
    }
    sub_0801AF24(D_030005CC, D_08033CF4, sub_08000D58(0x11));
    sub_080006FC(D_030005CC, -1, 0x10 - lineOffset, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CF4, GAME_LEVEL_NAME);
    sub_080006FC(D_030005CC, -1, 0x11 - lineOffset, 0xE, 0);
}
