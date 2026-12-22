#include "common.h"

struct Vec3 {
    s32 x, y, z;
};
struct Object {
    struct Vec3 v0;
    u8 pC[8];
    struct Vec3 v14;
    struct Vec3 pos;
    u8 p2C[0x58 - 0x2C];
    s32 type;
    u8 p5C[4];
    s32 floorY;
    u32 flags;
    u8 p68[0x10];
    s32 f78;
    s32 f7C;
    s32 linkId;
    s32 parentId;
    s32 f88;
    u8 p8C[0xC];
    struct Object *next;
    u8 p9C[0xC];
    struct Object *link;
    u8 pAC[8];
    struct Object *parent;
    u8 pB8[0xC];
    u8 *fC4;
    struct Vec3 *points;
    u8 pCC[0x106 - 0xCC];
    u16 f106;
    u16 id;
    u8 p10A[0x128 - 0x10A];
    u8 f128;
    u8 f129;
    u8 p12A[5];
    u8 onFloor;
    u8 p130[4];
    u8 pointCount;
    u8 p135[4];
    u8 f139;
    u8 noCulling;
    u8 p13B[3];
    u8 direction;
};
struct GameState {
    u8 p0[0x1A];
    u8 mode;
    u8 p1B[0x5C - 0x1B];
    struct Vec3 playerStart;
    u8 p68[0x168 - 0x68];
    u8 *levelDataEnd;       /* first byte after the object records */
};
struct S_A23C {
    u8 p0[0x1D0];
    s32 f1D0;
};
struct Map {
    u32 width;
    s32 stride;
};
extern u16 D_03003D34;              /* id of the object being loaded */
extern struct Object *D_030032B8;   /* current object */
extern struct Object *D_030032B0;   /* list of all objects */
extern struct Object *D_03000A1C;   /* the player */
extern struct GameState *D_03000A18;
extern struct S_A23C *D_030001C4;
extern struct Map *D_03003D3C;
extern u8 *D_03003D40;              /* floor heights of the map */
extern struct Object *sub_08003528(s32);    /* creates an object */
extern void sub_080048BC(struct Object *, struct Vec3 *);
extern s32 sub_0800493C(struct Object *, s32);
extern void sub_080049B4(struct Object *);
extern void sub_080115E8(void *, s32);

static inline s32 FloorHeightAt(s32 worldX, s32 worldZ)
{
    s32 x = ((worldX >> 8) + 4) >> 3;
    s32 z = ((worldZ >> 8) + 4) >> 3;
    s32 index = (x + z) >> 1;

    index += (x - z) * D_03003D3C->stride;
    return D_03003D40[index] & 0x7F;
}

/* Creates a level's objects from its packed records, then resolves the ids that link them together. */
void sub_0800A23C(u32 *data)
{
    u32 count;
    u32 i;
    struct Object *obj;
    struct Object *other;

    D_03003D34 = 0;
    count = *data++;
    for (i = 0; i < count; i++)
    {
        s32 type = *data++;
        s32 pointCount = *data++;
        u16 half;
        s32 linkId;
        s32 parentId;

        D_030032B8 = sub_08003528(0);
        obj = D_030032B8;
        obj->type = type;
        D_030032B8->points = (struct Vec3 *)data;
        obj->pos = *(struct Vec3 *)data;
        obj->v14 = obj->pos;
        obj->v0 = obj->v14;
        data += pointCount * 3;
        obj->pointCount = pointCount;
        half = *((u16 *)data)++;
        obj->f129 = half;
        obj->f128 = half;
        half = *((u16 *)data)++;
        obj->direction = half;
        obj->fC4 = (u8 *)data;
        data += 4;
        obj->f106 = *(u8 *)data;
        data++;
        obj->f78 = *data++;
        obj->f7C = *data++;
        linkId = *data++;
        obj->linkId = linkId;
        parentId = *data++;
        obj->parentId = parentId;
        obj->id = D_03003D34;
        obj->flags |= 4;
        if (obj->parentId > 0)
        {
            sub_080049B4(obj);
            obj->noCulling = 1;
            obj->flags |= 0x400;
        }
        D_030001C4->f1D0 = 0;
        sub_080115E8((u8 *)obj + 0xE4, sub_0800493C(obj, obj->type));
        if (D_030001C4->f1D0 != 0)
            obj->flags |= 8;
        D_030001C4->f1D0 = 0;
        obj->floorY = -FloorHeightAt(obj->pos.x, obj->pos.z) << 11;
        obj->f88 = obj->floorY;
        obj->f139 = 0;
        if (obj->pos.y == obj->floorY)
            obj->onFloor = 1;
        sub_080048BC(obj, &obj->pos);
        if (D_03000A18->mode != 5)
            sub_080049B4(obj);
        D_03003D34++;
    }
    if (D_03000A1C != 0)
    {
        D_03000A18->playerStart = D_03000A1C->pos;
        D_03000A1C->onFloor = 1;
    }
    D_03000A18->levelDataEnd = (u8 *)data;
    for (obj = D_030032B0; obj != 0; obj = obj->next)
    {
        for (other = D_030032B0; other != 0; other = other->next)
        {
            if (obj->linkId == other->id)
                obj->link = other;
        }
    }
    for (obj = D_030032B0; obj != 0; obj = obj->next)
    {
        if (obj->parentId > 0)
        {
            for (other = D_030032B0; other != 0; other = other->next)
            {
                if (obj->parentId == other->id)
                    obj->parent = other;
            }
        }
    }
}
