#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct Object Object;
struct Object {
    u8 pad0[0xC]; s32 screenX; s32 screenY; u8 pad14[0x20 - 0x14]; Vec3 pos; u8 pad2C[0x64 - 0x2C]; u32 flags;
    u8 pad68[0x94 - 0x68]; Object *prev; Object *next; Object *child; u8 padA0[0xC];
    Object *activeNext; Object *activePrev;
    u8 padB4[8]; u8 *drawOffset; u8 padC0[0x10C - 0xC0]; u16 childAnim; u8 pad10E[0x12A - 0x10E]; u8 dead; u8 active;
    u8 pad12C[0x138 - 0x12C]; u8 flags2; u8 pad139; u8 noCulling;
};
typedef struct { u8 pad[0xC]; u32 flags; u8 pad10[0x28]; s32 cameraX; s32 cameraY; } GameState;
typedef struct { s32 left, top, right, bottom; } Bounds;

#define OBJ_FLAG_ATTACHED 0x20
#define OBJ_FLAG_KILL_OFFSCREEN 0x200000
#define OBJ_FLAG_ACTIVE_OFFSCREEN 0x400000
#define OBJ_FLAG2_SCREEN_SPACE 4
#define GAME_FLAG_FREEZE_CULLING 0x10
#define OBJECTS_PER_FRAME 0x10

extern Object *D_030033D4;      /* where the next frame's pass resumes */
extern Object *D_030032B0;      /* list of all objects */
extern Object *D_030032BC;      /* list of active objects */
extern Bounds D_03003D24;       /* visible area */
extern GameState *D_03000A18;
extern u16 D_030032B4;          /* object count */
extern s16 D_03003D18;          /* top of the free object stack */
extern u16 D_03003D1A;          /* active object count */
extern Object *D_03003518[];    /* free object stack */
extern void sub_08003474(Object *);    /* kills an object */
extern void sub_0800373C(Object *);    /* spawns an object's child */

static inline void Destroy(Object *obj)
{
    if (obj->prev)
        obj->prev->next = obj->next;
    else
        D_030032B0 = obj->next;
    if (obj->next)
        obj->next->prev = obj->prev;
    if (obj)
    {
        D_030032B4--;
        D_03003D18++;
        D_03003518[D_03003D18] = obj;
    }
}

static inline void Activate(Object *obj)
{
    if (!obj->active)
    {
        obj->activeNext = D_030032BC;
        D_030032BC = obj;
        obj->activePrev = 0;
        if (obj->activeNext)
            obj->activeNext->activePrev = obj;
        obj->noCulling = 0;
        obj->active = 1;
        D_03003D1A++;
    }
}

static inline void Deactivate(Object *obj)
{
    if (obj->active)
    {
        if (obj->activePrev)
            obj->activePrev->activeNext = obj->activeNext;
        else
            D_030032BC = obj->activeNext;
        if (obj->activeNext)
            obj->activeNext->activePrev = obj->activePrev;
        obj->active = 0;
        D_03003D1A--;
    }
}

/* Isometric projection of a world position (8.8 fixed point) to screen coordinates. */
static inline void Project(Object *obj, Vec3 pos)
{
    s32 x = pos.x;
    obj->screenX = (pos.z + x) * 2;
    obj->screenY = pos.x - pos.z + pos.y;
    obj->screenX >>= 8;
    obj->screenY >>= 8;
}

/* Each frame, checks the next few objects: frees dead ones and activates or deactivates the rest by distance from the camera. */
void sub_08003818(void)
{
    Object *obj;
    Bounds activation;
    u16 remaining;

    if (D_030033D4 == 0)
        D_030033D4 = D_030032B0;
    obj = D_030033D4;
    D_03003D24.left = D_03000A18->cameraX - 0x40;
    D_03003D24.top = D_03000A18->cameraY - 0x40;
    D_03003D24.right = D_03000A18->cameraX + 0xF0;
    D_03003D24.bottom = D_03000A18->cameraY + 0xA0;
    activation.left = D_03000A18->cameraX - 100;
    activation.top = D_03000A18->cameraY - 100;
    activation.right = D_03000A18->cameraX + 340;
    activation.bottom = D_03000A18->cameraY + 260;
    remaining = OBJECTS_PER_FRAME;
    while (obj != 0 && remaining-- != 0)
    {
        if (obj->noCulling == 0)
        {
            if (obj->dead)
                Destroy(obj);
            else if (!(obj->flags & OBJ_FLAG_ATTACHED))
            {
                if (obj->flags2 & OBJ_FLAG2_SCREEN_SPACE)
                    Activate(obj);
                else if (!(D_03000A18->flags & GAME_FLAG_FREEZE_CULLING))
                {
                    Project(obj, obj->pos);
                    if (obj->drawOffset)
                    {
                        obj->screenX -= obj->drawOffset[0];
                        obj->screenY -= obj->drawOffset[1];
                    }
                    if (obj->screenX >= activation.left && obj->screenX <= activation.right
                        && obj->screenY >= activation.top && obj->screenY <= activation.bottom)
                    {
                        if (obj->childAnim && !obj->child)
                            sub_0800373C(obj);
                        Activate(obj);
                    }
                    else if (obj->flags & OBJ_FLAG_KILL_OFFSCREEN)
                        sub_08003474(obj);
                    else if (obj->flags & OBJ_FLAG_ACTIVE_OFFSCREEN)
                        Activate(obj);
                    else
                        Deactivate(obj);
                }
            }
        }
        obj = obj->next;
    }
    D_030033D4 = obj;
}
