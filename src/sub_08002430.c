#include "common.h"

struct LanguageIcon { u8 pad[0x70]; u32 language; u8 pad2[0x112 - 0x74]; s16 scale; u8 pad3[0x127 - 0x114]; u8 reloadAnim; };
extern u8 *D_03000A18;          /* game state; the selected language is at 0x12C */
extern u8 D_030032AA;           /* pulse angle */
extern s16 D_0801F058[];        /* sine table, amplitude 0x100 */
extern void sub_0800431C(struct LanguageIcon *, s32, s32);   /* set sprite animation */

#define SCALE_NORMAL 0x100

/* Update for a language menu icon: loads its animation, pulses it while selected and eases it back to normal size otherwise. */
void sub_08002430(struct LanguageIcon *icon) {
    s32 animId;
    if (icon->reloadAnim != 0 && icon->language <= 4) {
        switch (icon->language) {
        case 4: animId = 0x26D; goto setAnim;
        case 0: animId = 0x26E; goto setAnim;
        case 1: animId = 0x26A; goto setAnim;
        case 2: animId = 0x26C;
        setAnim:
            sub_0800431C(icon, animId, 0);
            break;
        case 3: sub_0800431C(icon, 0x26B, 0); break;
        }
    }
    if (icon->language == *(s8 *)(D_03000A18 + 0x12C)) {
        s32 sine = D_0801F058[D_030032AA];
        icon->scale = ((sine * 9) >> 6) + SCALE_NORMAL;
        D_030032AA -= 4;
    } else {
        s16 *scale = &icon->scale;
        s16 current = *scale;
        s16 normal;
        if (current != SCALE_NORMAL) {
            normal = SCALE_NORMAL;
            if (current <= 0xFF) {
                *scale += 4;
                if (*scale <= normal) goto end;
            } else {
                if (current <= normal) goto end;
                *scale -= 4;
                if (*scale > 0xFF) goto end;
            }
            *scale = normal;
        }
end:;
    }
}
