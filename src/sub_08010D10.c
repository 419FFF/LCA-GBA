#include "common.h"

typedef struct { u8 pad[4]; s32 amount; } PlayerStats;
typedef struct { u8 pad[0xC]; u32 flags; } GameState;
extern u8 D_030005CC[];                 /* text buffer */
extern u8 D_08031578[];                 /* "%s %d" */
extern u8 D_08031580[];                 /* "%s" */
extern u8 D_08031584[];                 /* "%c %s" */
extern u16 D_03004018, D_03004016;      /* two counts shown and spent here */
extern u32 D_030009D8;                  /* frame counter */
extern PlayerStats *D_030001C8;
extern GameState *D_03000A18;
extern u32 sub_08000D58(s32);           /* get a UI string */
extern void sub_0801AF24();             /* sprintf */
extern void sub_080006FC(void *, s32, s32, s32, s32);   /* draw text */
extern s32 sub_080193AC(s32, s32);      /* divide */
extern void sub_0801835C(s32, s32, s32);    /* play sound */

#define TEXT_CENTERED -1
#define AMOUNT_STEP 600

/* Draws a three-line menu panel; every 16 frames, spends one of D_03004016 to add 600 to the player's amount, up to a limit. */
void sub_08010D10(void) {
    sub_0801AF24(D_030005CC, D_08031578, sub_08000D58(0), D_03004018);
    sub_080006FC(D_030005CC, TEXT_CENTERED, 11, 14, 0);
    if (!(D_030009D8 & 0xF) && D_03004016 != 0) {
        PlayerStats *stats = D_030001C8;
        s32 amount = stats->amount;
        if (sub_080193AC(amount, AMOUNT_STEP) <= 0x62)
            stats->amount = amount + AMOUNT_STEP;
        sub_0801835C(3, 0x3F, 0);
        D_03000A18->flags |= 0x100;
        D_03004016--;
    }
    sub_0801AF24(D_030005CC, D_08031580, sub_08000D58(1));
    sub_080006FC(D_030005CC, TEXT_CENTERED, 13, 14, 0);
    sub_0801AF24(D_030005CC, D_08031584, '#', sub_08000D58(0x57));
    sub_080006FC(D_030005CC, TEXT_CENTERED, 14, 14, 0);
}
