#include "common.h"

#define ROWS 5
#define TEXT_CENTERED -1
#define COLOR_NORMAL 0xE
#define COLOR_HIGHLIGHT 0xF

extern u8 D_030005CC[];         /* text buffer */
extern u8 D_08033D18[];         /* "%s" */
extern u8 D_08033D1C[];         /* "%02d%c" */
extern u8 D_08033D24[];         /* "%c%02d" */
extern u8 D_08033D2C[];         /* "%c %s" */
extern u8 D_0300430C[];         /* count shown so far in each row */
extern u32 *D_030001C4;         /* stats: a (total, found) pair per row from word 0x65 */
extern u16 D_03005F90;          /* frames until the tick sound may play again */
extern u16 D_03006528;          /* rating: maximum */
extern u16 D_0300652A;          /* rating: score */
extern u8 D_03006520;           /* tally finished */
extern s8 D_03006522;           /* row being counted up, -1 when done */
extern u32 D_03006524;          /* frame counter */
extern void sub_080006FC(void *, s16, s32, s32, s32);  /* draw text: str, x, y, color */
extern s32 sub_08000D58(s32);                          /* get game string by id */
extern void sub_08014D10(u16, u16);                    /* show the rating */
extern void sub_0801835C(s32, s32, s32);               /* play sound: id, volume, channel */
extern void sub_0801AF24(void *, void *, ...);         /* sprintf */

/* Results screen, once per frame: draws the "found/total" rows and counts them up one row at a time. */
void sub_08014E74(void)
{
    s32 row;
    s32 color;
    u16 statIndex = 0x65;
    sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(4));
    sub_080006FC(D_030005CC, TEXT_CENTERED, 3, COLOR_HIGHLIGHT, 0);
    for (row = 0; row < ROWS; row++) {
        color = COLOR_NORMAL;
        if (row == D_03006522)
            color = COLOR_HIGHLIGHT;
        sub_0801AF24(D_030005CC, D_08033D1C, D_0300430C[row], '/');
        sub_080006FC(D_030005CC, row * 5 + 3, 7, color, 0);
        sub_0801AF24(D_030005CC, D_08033D24, '/', D_030001C4[statIndex]);
        sub_080006FC(D_030005CC, row * 5 + 4, 8, color, 0);
        statIndex += 2;
    }
    if (D_03006522 != -1) {
        if ((D_03006524 & 3) == 0) {
            u8 shown = D_0300430C[D_03006522];
            if (shown == D_030001C4[D_03006522 * 2 + 0x66]) {
                if (shown != 0 && D_03005F90 == 0) {
                    sub_0801835C(3, 0x3F, 0);
                    D_03005F90 = 10;
                }
                D_03006522++;
                if (D_03006522 > ROWS - 1) {
                    D_03006522 = -1;
                    sub_08014D10(D_0300652A, D_03006528);
                }
            } else {
                D_0300430C[D_03006522] = shown + 1;
            }
        }
    } else {
        sub_0801AF24(D_030005CC, D_08033D18, sub_08000D58(5));
        sub_080006FC(D_030005CC, TEXT_CENTERED, 10, COLOR_NORMAL, 0);
        sub_0801AF24(D_030005CC, D_08033D2C, '#', sub_08000D58(0x57));
        sub_080006FC(D_030005CC, TEXT_CENTERED, 0xF, COLOR_NORMAL, 0);
        D_03006520 = 1;
    }
    if (D_03005F90 != 0)
        D_03005F90--;
    D_03006524++;
}
