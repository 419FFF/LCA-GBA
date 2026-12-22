#include "common.h"

typedef struct {
    u8 p0[0x20]; s32 screenX; u8 p1[0x20]; s32 baseX; u8 p2[0x28]; s32 animation;
    u8 p3[0x8C]; u16 itemId; u8 p4[0xC]; s16 slidePhase; u8 p5[0x17]; u8 isNew;
} Object;
typedef struct { u8 p[0xC]; u32 flags; } GameState;
extern GameState *D_03000A18;
extern s32 *D_030001C4;       /* count of each item */
extern s32 D_03003E4C[];      /* per item, indexed from item 0x40 */
extern s16 D_0801F058[];      /* sine table */
void sub_08003474(Object *);  /* remove object */
void sub_0800431C(Object *, s32, s32); /* set animation */

/* Update of an item icon: slides in while the item's count is nonzero, slides out and removes itself at zero. */
void sub_0800B198(Object *icon) {
    s32 count;
    if (D_03000A18->flags & 0x10) {
        icon->screenX = -0x40;
        icon->slidePhase = 0;
        return;
    }
    if (icon->isNew != 0) sub_0800431C(icon, icon->animation, 0xF);
    count = D_030001C4[icon->itemId];
    if (count == 0) {
        if (icon->slidePhase > -0x40) {
            s32 x = icon->baseX + 0xD0;
            icon->screenX = x - D_0801F058[icon->slidePhase & 0xFF] / 8;
            icon->slidePhase -= 5;
        } else {
            sub_08003474(icon);
            D_03003E4C[icon->itemId - 0x40] = count;
        }
    } else {
        if (icon->slidePhase <= 0x7F) {
            s32 x = icon->baseX + 0xD0;
            icon->screenX = x - D_0801F058[icon->slidePhase & 0xFF] / 8;
            icon->slidePhase += 5;
        }
    }
}
