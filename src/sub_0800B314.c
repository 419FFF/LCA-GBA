#include "common.h"

typedef struct { s32 x, y; } Vec2;
typedef struct { u16 frame; s16 x; s16 y; u8 anim; u8 pad7; void (*update)(void); } HudItem;
typedef struct {
    u8 pad0[0x24]; s32 y; u8 pad28[0x44-0x28]; s32 homeX; s32 homeY; u8 pad4C[0x6C-0x4C]; s32 slotX; s32 frame;
    u8 pad74[0x100-0x74]; u16 itemId; u8 pad102[0x128-0x102]; u8 anim; u8 pad129[0x138-0x129]; u8 flags;
} Sprite;
extern void sub_0800AFB4(void);             /* update: item kept in the slot grid */
extern void sub_0800B198(void);             /* update: item that bobs in and out */
extern Sprite *sub_08003528(s32);           /* new sprite */
extern void sub_0800B288(Vec2 *, Sprite *); /* take a free slot and return its position */
extern void sub_08004924(Sprite *, void (*)(void)); /* set update function */
extern u8 D_03005EDE;                       /* item id to check this call, 0x40..0x57 */
extern s32 *D_030001C4;                     /* flags, indexed by item id */
extern Sprite *D_03003E4C[];                /* icon of each item, or NULL */
extern u8 D_03003E48;                       /* next height for a bobbing icon */
extern HudItem D_08030FA0[];

/* Checks one of the 24 items per call and creates its on-screen icon if it's flagged and has none. */
void sub_0800B314(void) {
    u8 item = D_03005EDE - 0x40;
    if (D_030001C4[D_03005EDE] != 0 && D_03003E4C[item] == 0) {
        Vec2 pos, slot;
        Sprite *sprite = sub_08003528(0);
        s32 y;
        sub_0800B288(&pos, sprite);
        slot = pos;
        sprite->flags |= 4;
        sprite->anim = D_08030FA0[item].anim;
        sprite->frame = D_08030FA0[item].frame;
        sprite->itemId = D_03005EDE;
        sprite->homeX = D_08030FA0[item].x;
        y = D_08030FA0[item].y;
        sprite->homeY = y;
        if (D_08030FA0[item].update == sub_0800AFB4) {
            sprite->slotX = slot.x;
            sprite->y = y + slot.y;
        } else if (D_08030FA0[item].update == sub_0800B198) {
            sprite->y = D_03003E48 + y;
            D_03003E48 -= 0x20;
            if (D_03003E48 == 0x18) D_03003E48 = 0x78;
        }
        sub_08004924(sprite, D_08030FA0[item].update);
        D_03003E4C[item] = sprite;
    }
    D_03005EDE++;
    if (D_03005EDE == 0x58) D_03005EDE = 0x40;
}
