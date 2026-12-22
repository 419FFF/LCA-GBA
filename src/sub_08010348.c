#include "common.h"

typedef struct { void *obj; u16 *anims; } Indicator;
typedef struct { u8 unk0[0x50]; s32 wantedIcon; u8 unk54[0x70 - 0x54]; s32 state; } Prompt;
extern Indicator D_0300406C;   /* sprite showing which button was pressed */
extern u16 D_030009D0;         /* newly pressed keys */
/* icon number assigned to each button: A, B, Up, Down, Left, Right */
extern u16 D_03004020, D_03004022, D_03004024, D_03004026, D_03004028, D_0300402A;
extern void sub_0800431C(void *, u16, s32); /* set sprite animation */
extern void sub_0801835C(s32, s32, s32);    /* play sound */

/* On a button press, shows that button and checks whether its icon is the one the prompt wants. */
void sub_08010348(Prompt *prompt) {
    u16 *icon;
    if (D_030009D0 & 1) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[1], 0x19);
        icon = &D_03004020;
    } else if (D_030009D0 & 2) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[2], 0x19);
        icon = &D_03004022;
    } else if (D_030009D0 & 0x40) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[3], 0x19);
        icon = &D_03004024;
    } else if (D_030009D0 & 0x80) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[4], 0x19);
        icon = &D_03004026;
    } else if (D_030009D0 & 0x20) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[5], 0x19);
        icon = &D_03004028;
    } else {
        goto checkRight;
    }
    if (prompt->wantedIcon == *icon) goto correct;
    prompt->state = 0x10;
    return;
checkRight:
    if (D_030009D0 & 0x10) {
        sub_0800431C(D_0300406C.obj, D_0300406C.anims[6], 0x19);
        if (prompt->wantedIcon == D_0300402A) {
correct:
            sub_0801835C(0x38, 0x3F, 0);
            prompt->state = 8;
        } else {
            prompt->state = 0x10;
        }
    }
}
