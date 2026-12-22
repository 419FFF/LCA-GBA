#include "common.h"

struct Object {
    u8 unk0[0x30]; s32 velY;
    u8 unk34[0x68]; struct Object *companion; struct Object *parent; struct Object *child; u8 unkA8[4]; struct Object *next; struct Object *prev;
    u8 unkB4[0x1C]; s32 unkD0;
    u8 unkD4[0x56]; u8 removed; u8 inList;
};
extern struct Object *D_030032BC; /* head of the active object list */
extern u16 D_03003D1A;            /* number of active objects */
s32 sub_0801A324(double);         /* double to s32 */

static inline void Object_Unlink(struct Object *obj)
{
    u8 *inListAddr;
    u8 *inListPtr;
    struct Object **prevAddr;
    struct Object **prevPtr;
    u32 inList;

    inListAddr = &obj->inList;
    inList = *inListAddr;
    inListPtr = inListAddr;
    if (inList)
    {
        struct Object **link;
        prevAddr = &obj->prev;
        link = (struct Object **)*prevAddr;
        prevPtr = prevAddr;
        if (link) link = (struct Object **)((u8 *)link + 0xAC); /* &prev->next */
        else link = &D_030032BC;
        *link = obj->next;
        if (obj->next)
            obj->next->prev = *prevPtr;
        *inListPtr = 0;
        D_03003D1A--;
    }
}

/* Removes an object from the active list, detaches its parent and child, and removes its companion too. */
void sub_08003474(struct Object *obj)
{
    if (obj == 0)
        return;
    obj->removed = 1;
    Object_Unlink(obj);
    obj->unkD0 = 0;
    if (obj->child != 0)
    {
        struct Object *child;
        obj->child->parent = 0;
        child = obj->child;
        child->velY = sub_0801A324((double)child->velY * 51.2);
    }
    if (obj->parent != 0)
        obj->parent->child = 0;
    if (obj->companion != 0)
        sub_08003474(obj->companion);
}
