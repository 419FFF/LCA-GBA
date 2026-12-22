#include "common.h"

typedef struct { s32 pad; s32 frames; } Timer;
typedef struct {
    u8 p0[0x20]; s32 x, y; u8 p1[0x68-0x28]; s32 flags; u8 p2[4]; s32 pulsing;
    u8 p3[0x100-0x74]; u16 pulseAngle; u8 p4[0x112-0x102]; s16 scale;
    u8 p5[0x127-0x114]; u8 needsInit; u8 unk128; u8 p6[0x133-0x129]; u8 unk133;
} Digit;

#define FRAMES_PER_SECOND 60
#define ANIM_DIGIT_0 0x1CC

extern Timer *D_030001C8;
extern u8 D_03003E45;       /* digit currently shown */
extern s16 D_0801F058[];    /* sine table, 0x100 = 1.0 */
s32 sub_08019558(s32, s32); /* unsigned division */
s32 sub_080195D0(s32, s32); /* unsigned remainder */
void sub_0800431C(void *, s32, s32); /* sets the animation */

/* Shows the timer's seconds units digit, making it pulse when it changes. */
void sub_0800B4E8(Digit *digit) {
    s32 value = sub_080195D0(sub_080195D0(sub_08019558(D_030001C8->frames, FRAMES_PER_SECOND), 60), 10);
    if (digit->needsInit != 0) {
        digit->unk128 = 0xD;
        digit->x = 0xBA;
        digit->y = 0x14;
        digit->unk133 = 1;
        digit->flags |= 0x300;
    }
    if (D_03003E45 != value) {
        digit->pulsing = 1;
    }
    if (digit->pulsing != 0) {
        digit->scale = 0x100 - D_0801F058[(u8)digit->pulseAngle] / 2;
        digit->pulseAngle += 12;
        if (digit->pulseAngle > 0x7F) {
            digit->pulsing = 0;
            digit->pulseAngle = 0;
        }
    } else {
        digit->scale = 0x100;
    }
    sub_0800431C(digit, value + ANIM_DIGIT_0, 0);
}
