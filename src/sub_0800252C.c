#include "common.h"

typedef struct {
    u8 pad00[0x20];
    s32 screenX, screenY;
    u8 pad28[0x40];
    u32 flags;
    u8 pad6c[4];
    u32 slot;
    u8 pad74[0x9E];
    u16 scale;
    u8 pad114[0x1F];
    u8 visible;
    u8 pad134[4];
    u8 status;
} GridObject;
void *sub_08003528(s32);                   /* spawn object at a position */
extern void sub_08004924(void *, void *);  /* set update callback */
extern void sub_08002430(void);            /* update of a slot object */

/* Spawns the five slot objects of a screen: a 2x2 grid and one in the middle, numbered 0 to 4. */
void sub_0800252C(void) {
    u16 slot;
    u16 unused;
    u16 row, column;
    GridObject *object;
    slot = 0;
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 2; column++) {
            object = sub_08003528(0);
            object->status |= 4;
            object->screenX = column * 0x78 + 0x3C;
            object->screenY = row * 0x49 + 0x24;
            object->visible = 1;
            object->flags |= 0x300;
            object->scale = 0x100;
            sub_08004924(object, sub_08002430);
            unused = slot;
            object->slot = slot++;
        }
    }
    object = sub_08003528(0);
    object->status |= 4;
    object->screenX = 0x78;
    object->screenY = 0x48;
    object->visible = 1;
    object->flags |= 0x300;
    object->scale = 0x100;
    sub_08004924(object, sub_08002430);
    object->slot = slot;
}
