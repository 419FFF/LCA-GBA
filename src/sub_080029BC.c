#include "common.h"

typedef struct { s32 image; u8 pad[0x34 - 4]; } Choice;
typedef struct {
    u16 fade;
    u8 pad2[0x17 - 2];
    u8 selected;
    u8 pad18[2];
    u8 state;
    u8 pad1B[0x84 - 0x1B];
    Choice choices[1];
} Game;
extern Game *D_03000A18;
extern void *D_030009DC;    /* VBlank callback */
extern u8 D_030001CC[];     /* OAM buffer */
extern u8 D_0801F534[];
extern u8 D_080310D8[];     /* palette */
extern u8 D_030032AC;
extern u16 D_030009D0;      /* newly pressed keys */
extern u16 D_030009CE;
extern u32 D_030009D8;      /* frame counter */
extern void sub_0800261C(void);
extern void sub_08000D10(s32);
extern void sub_08000DFC(s32, void *);
extern void sub_0800252C(void);
extern void sub_08002E70(void);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern void sub_0800A7F8(u8, s32, s32);
extern u8 sub_0800AC94(void *);
extern void sub_0801835C(s32, s32, s32);    /* play sound */
extern void sub_08019350(void *, void *, u32);  /* CpuFastSet */
extern void sub_08019368(void);             /* VBlankIntrWait */

/* Sets up the selection screen and runs it until A or Start is pressed and the screen has faded out. */
void sub_080029BC(void) {
    s32 offscreenY, zero;
    s32 confirmed = 0;
    Game *game;
    *(vu16 *)0x04000000 = 0;
    *(vu16 *)0x05000000 = 0;
    D_030009DC = 0;
    offscreenY = 0xA0;
    sub_08019350(&offscreenY, D_030001CC, 0x01000100);
    sub_0800A7F8(sub_0800AC94(D_0801F534), 1, 0);
    sub_08004A60();
    sub_0800252C();
    sub_08000DFC(*(s32 *)((u8 *)D_03000A18 + 0x174), D_080310D8);
    game = D_03000A18;
    game->fade = 0xF;
    D_030009DC = sub_08002E70;
    if (game->state == 7) {
        do {
            sub_08019368();
            sub_08000D10(0);
            zero = 0;
            sub_08019350(&zero, (void *)D_03000A18->choices[D_03000A18->selected].image, (void *)0x01000200);
            sub_0800261C();
            sub_08003818();
            sub_08003B80();
            sub_08004258();
            sub_0800A020();
            D_030032AC = 1;
            if (confirmed == 0) {
                if (D_030009D0 & 8) {
                    sub_0801835C(0x38, 0x3F, 0);
                    confirmed = 1;
                }
                if (D_030009D0 & 1) {
                    sub_0801835C(0x38, 0x3F, 0);
                    confirmed = 1;
                }
            }
            switch (confirmed) {
            case 0:
                /* fade in */
                if (!(D_030009D8 & 1)) {
                    if (D_03000A18->fade != 0) D_03000A18->fade--;
                }
                break;
            case 1:
                /* fade out, then leave */
                if (!(D_030009D8 & confirmed)) {
                    if (++D_03000A18->fade > 0xE) {
                        D_03000A18->state = 6;
                        D_030009D0 = D_030009CE = 0;
                    }
                }
                break;
            }
        } while (D_03000A18->state == 7);
    }
}
