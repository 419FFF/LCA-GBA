#include "common.h"

/* A sprite, as the HUD's item icons use it. */
typedef struct {
    u8 pad0[0x20];
    s32 x;
    s32 y;
    u8 pad28[0x6C - 0x28];
    s32 slotX;
    s32 animId;
    u8 pad74[4];
    s32 slotColumn;
    s32 slotRow;
    u8 pad80[0x100 - 0x80];
    u16 itemId;
    u8 pad102[0x10E - 0x102];
    s16 slideAngle;
    u8 pad110[0x127 - 0x110];
    u8 reloadAnim;
} ItemIcon;
typedef struct { u8 pad[0xC]; u32 flags; } GameState;
extern GameState *D_03000A18;       /* game state */
extern s32 **D_030001C4;            /* count of each item, indexed by item id */
extern u8 D_03003E46;               /* y of the last grid slot freed */
extern s32 D_03003E4C[];            /* icon sprite of each item, or 0 */
extern u8 D_03003FB2[];             /* used flags of the 2x6 icon grid */
extern s16 D_0801F058[];            /* sine table, amplitude 0x100 */
extern void sub_08003474(ItemIcon *);                /* destroy sprite */
extern void sub_0800431C(ItemIcon *, s32, s32);      /* set sprite animation */

/* Update for an item icon in the HUD grid: swings in while the item is held, swings out and frees its slot once it isn't. */
void sub_0800AFB4(ItemIcon *icon) {
    s32 count;
    if (D_03000A18->flags & 0x10) {
        icon->x = -0x40;
        icon->slideAngle = 0;
        return;
    }
    if (icon->reloadAnim != 0) {
        sub_0800431C(icon, icon->animId, 0xF);
    }
    count = ((s32 *)D_030001C4)[icon->itemId];
    if (count == 0) {
        if (icon->slideAngle > -0x40) {
            s32 offset = D_0801F058[icon->slideAngle & 0xFF] / 16;
            offset += 10;
            icon->x = offset + icon->slotX;
            icon->slideAngle -= 5;
        } else {
            D_03003E46 = icon->y;
            sub_08003474(icon);
            D_03003E4C[icon->itemId - 0x40] = count;
            D_03003FB2[icon->slotRow + icon->slotColumn * 6] = count;
        }
    } else {
        if (icon->slideAngle <= 0x7F) {
            s32 offset = D_0801F058[icon->slideAngle & 0xFF] / 16;
            offset += 10;
            icon->x = offset + icon->slotX;
            icon->slideAngle += 5;
        }
    }
}
