#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct Object Object;
struct Object {
    V3 pos; s32 screenX; s32 screenY; V3 pos2; V3 pos3; u8 pad2c[0x60 - 0x2c]; s32 floor; u32 flags;
    u8 pad68[0x74 - 0x68]; s32 unk74;
    u8 pad78[0x80 - 0x78]; s32 unk80; u8 pad84[0x94 - 0x84]; Object *allPrev; Object *allNext; u8 pad9c[0xAC - 0x9C];
    Object *activeNext; Object *activePrev; u8 padB4[0xBC - 0xB4]; u8 *origin; u8 padC0[0x11F - 0xC0]; s8 unk11F; s8 unk120; u8 unk121;
    u8 unk122; u8 pad123[0x127 - 0x123]; u8 isNew; u8 pad128[0x12B - 0x128]; u8 isActive; u8 pad12c[0x134 - 0x12C];
    u8 unk134; u8 pad135[0x139 - 0x135]; u8 unk139; u8 unk13A; u8 pad13b[0x140 - 0x13B];
};
typedef struct { u8 pad[0xC]; u32 flags; u8 pad2[0xA]; u8 mode; } Game;
extern s16 D_03003D18;          /* top index of the free object stack */
extern u16 D_03003D1A;          /* active object count */
extern u16 D_030032B4;          /* object count */
extern Object *D_03003518[];    /* free object stack */
extern Object D_030033D8;       /* spare object used when the stack is empty */
extern Object *D_030032B0;      /* list of all objects */
extern Object *D_030032BC;      /* list of active objects */
extern Game *D_03000A18;
extern s32 D_0801F564[];
extern void sub_08019350(const void *, void *, u32);   /* CpuFastSet */
extern void *sub_0801AE94(void *, int, u32);           /* memset */
extern s32 sub_0800ADC8(s32, s32);                     /* floor height at (x, z) */

static inline void Fill(void *dst, u32 size)
{
    vu32 zero = 0;
    sub_08019350((void *)&zero, dst, 0x01000000 | (size / 4));
}

static inline void Clear(void *dst, u32 size)
{
    sub_0801AE94(dst, 0, size);
}

static inline void Activate(Object *obj)
{
    if (obj->isActive == 0) {
        obj->activeNext = D_030032BC;
        D_030032BC = obj;
        obj->activePrev = NULL;
        if (obj->activeNext != NULL)
            obj->activeNext->activePrev = obj;
        obj->unk13A = 0;
        obj->isActive = 1;
        D_03003D1A++;
    }
}

/* Isometric projection of the object's position to screen coordinates. */
static inline void Project(Object *obj)
{
    V3 p = obj->pos3;
    s32 x = p.x;
    obj->screenX = (p.z + x) * 2;
    obj->screenY = p.x - p.z + p.y;
    obj->screenX >>= 8;
    obj->screenY >>= 8;
}

/* Allocates and initializes a game object at the given position (may be NULL). */
Object *sub_08003528(V3 *position)
{
    Object *obj;

    if (D_03003D18 > 0) {
        obj = D_03003518[D_03003D18];
        D_03003D18--;
        Fill(obj, sizeof(Object));
    } else {
        obj = &D_030033D8;
        Clear(obj, sizeof(Object));
    }
    if (obj == NULL)
        return NULL;
    obj->allNext = D_030032B0;
    D_030032B0 = obj;
    obj->allPrev = NULL;
    if (obj->allNext != NULL)
        obj->allNext->allPrev = obj;
    if (position != NULL) {
        obj->pos = *position;
        obj->pos2 = obj->pos;
        obj->pos3 = obj->pos2;
    }
    obj->isNew = 1;
    obj->unk139 = 1;
    obj->flags |= 0x40110000;
    obj->unk74 = D_0801F564[5];
    obj->unk80 = -1;
    obj->unk122 = 1;
    obj->unk134 = 1;
    obj->unk121 = 0xFF;
    obj->unk11F = -1;
    obj->unk120 = -1;
    obj->floor = sub_0800ADC8(obj->pos3.x, obj->pos3.z);
    if (D_03000A18->mode == 5) {
        Activate(obj);
        obj->flags = (obj->flags & 0xFFEFFFFF) | 0x400000;
    } else if (!(D_03000A18->flags & 0x80)) {
        Activate(obj);
    }
    Project(obj);
    if (obj->origin != NULL) {
        obj->screenX -= obj->origin[0];
        obj->screenY -= obj->origin[1];
    }
    D_030032B4++;
    return obj;
}
