#include "common.h"

#define CHILD_LAYER 12

typedef struct Object {
    u8 pad0[0x64];
    u32 flags;
    u8 pad68[0x40];
    void *owner;
    struct Object *activeNext;
    struct Object *activePrev;
    u8 padB4[0x74];
    u8 layer;
    u8 pad129[2];
    u8 isActive;
} Object;
typedef struct {
    u8 pad0[0x14];
    u8 prevPos[0xC];
    u8 pos[0x7C];
    Object *child;
    u8 padA0[0x1C];
    u8 *frameInfo;
    u8 padC0[0x10];
    s32 animData;
    u8 padD4[0x38];
    u16 childAnim;
} ParentObject;
extern Object *D_030032BC;          /* list of active objects */
extern u16 D_03003D1A;              /* active object count */
Object *sub_08003528(void *);
s32 sub_0800431C(void *, u16, s32);
s32 sub_0800441C(void *);
s32 sub_0800947C(void *, void *, void *, void *);

/* Creates the object's child sprite at its position, taken off the active list and linked back to its owner. */
void sub_0800373C(ParentObject *parent)
{
    if (parent->animData != 0) {
        Object *child;
        parent->child = sub_08003528(parent->pos);
        child = parent->child;
        if (child->isActive != 0) {
            if (child->activePrev != 0) {
                child->activePrev->activeNext = child->activeNext;
            } else {
                D_030032BC = child->activeNext;
            }
            if (child->activeNext != 0) {
                child->activeNext->activePrev = child->activePrev;
            }
            child->isActive = 0;
            D_03003D1A--;
        }
        parent->child->layer = CHILD_LAYER;
        sub_0800431C(parent->child, parent->childAnim, 0);
        sub_0800441C(parent->child);
        if (parent->animData != 0) {
            sub_0800947C(parent, parent->pos, parent->prevPos, parent->frameInfo + 0x10);
        }
        parent->child->owner = parent;
        parent->child->flags |= 0x20;
        parent->child->flags &= 0xFFFEFFFF;
    }
}
