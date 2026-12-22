#include "common.h"

#define A_BUTTON 1
#define START_BUTTON 8
#define SOUND_CONFIRM 0x37
#define LAST_LEVEL 0xF
/* byte offsets into the game state */
#define GAME_LEVEL 0x14
#define GAME_MODE 0x1A
#define GAME_F12F 0x12F
#define GAME_TITLE_TEXT 0x136
#define GAME_F156 0x156

extern u8 D_030005CC[];     /* text formatting buffer */
extern u16 D_030009D0;      /* newly pressed buttons */
extern u8 *D_03000A18;      /* game state */
extern u8 D_0300430C[];     /* the five counters shown on the first page */
extern u8 D_03006518;
extern u32 D_0300651C;
extern u8 D_03006520;       /* the counters have finished */
extern u8 D_03006521;       /* the next page needs setting up */
extern u8 D_03006522;       /* counter being counted up */
extern u8 D_03006523;       /* page of the screen */
extern u32 D_03006524;      /* frame counter */
extern u16 D_03006528;
extern u16 D_0300652A;
extern u8 D_08033D18[];     /* "%s" */
extern u8 D_08033D2C[];     /* "%c %s" */
extern u8 D_08033D34[];     /* "%c%s%c" */
extern void sub_080006FC();     /* draws a string */
extern s32 sub_08000D58();      /* returns a game text by number */
extern void sub_0800AC60();
extern void sub_08014B1C(void);
extern void sub_08014C88(void);
extern void sub_08014E74(void); /* updates the counting page */
extern void sub_0801835C();     /* plays a sound */
extern void sub_0801AE94();     /* memset */
extern void sub_0801AF24();     /* sprintf */

/* Runs the two-page results screen: counts up the totals, then shows the next level's page and leaves. */
void sub_0801505C(void)
{
    switch (D_03006523)
    {
    case 0:
        if (D_03006521)
            sub_08014B1C();
        sub_0801AF24(D_030005CC, D_08033D34, '"', D_03000A18 + GAME_TITLE_TEXT, '"');
        sub_080006FC(D_030005CC, -1, 1, 0xF, 0);
        sub_08014E74();
        if (D_03006520 && (D_030009D0 & (A_BUTTON | START_BUTTON)))
        {
            D_03006521 = 1;
            D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
            D_03006520 = 0;
            sub_0801AE94(D_0300430C, 0, 5);
            sub_0801835C(SOUND_CONFIRM, 0x3F, 0);
            if (D_03000A18[GAME_LEVEL] <= LAST_LEVEL - 1)
            {
                D_03000A18[GAME_LEVEL]++;
                sub_0800AC60(D_03000A18[GAME_LEVEL], D_03000A18 + GAME_F156);
            }
            D_03006523++;
        }
        break;
    case 1:
        if (D_03000A18[GAME_LEVEL] <= LAST_LEVEL - 1)
        {
            if (D_03006521)
                sub_08014C88();
            sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(7));
            sub_080006FC(D_030005CC, -1, 1, 0xE, 0);
            sub_0801AF24(D_030005CC, D_08033D2C, '#', sub_08000D58(0x57));
            sub_080006FC(D_030005CC, -1, 0xF, 0xE, 0);
            if (D_030009D0 & (A_BUTTON | START_BUTTON))
            {
                sub_0801835C(SOUND_CONFIRM, 0x3F, 0);
                D_03006521 = 1;
                D_03006520 = D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
                sub_0801AE94(D_0300430C, 0, 5);
                D_03006523 = 0;
                D_03000A18[GAME_MODE] = 3;
            }
        }
        else
        {
            D_03006521 = 1;
            D_03006520 = D_03006524 = D_0300651C = D_03006518 = D_03006522 = D_0300652A = D_03006528 = 0;
            sub_0801AE94(D_0300430C, 0, 5);
            D_03006523 = 0;
            D_03000A18[GAME_F12F] = 1;
            D_03000A18[GAME_MODE] = 2;
        }
        break;
    }
}
