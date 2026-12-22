#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct Obj Obj;
struct Obj {
    u8 p0[0xC]; s32 unkC; s32 unk10; Vec3 pos; Vec3 prev; Vec3 vel;
    u8 p3[0x58 - 0x38]; s32 anim; s32 unk5C; s32 unk60; u32 unk64; u32 unk68;
    u8 p4[0xA0 - 0x6C]; Obj *parent; u8 p5[0xBC - 0xA4]; u8 *unkBC; u8 p6[0xD0 - 0xC0]; s32 unkD0;
    u8 p7[0xE4 - 0xD4]; u8 subE4[0x118 - 0xE4]; u16 unk118; u8 p8[0x12F - 0x11A]; u8 unk12F; u8 p9;
    u8 unk131; u8 p10; u8 unk133; u8 p11[5]; u8 unk139;
};
typedef struct { u8 p[0x11C]; s32 unk11C; } Sub188;
typedef struct { u8 p0[8]; u32 unk8; u8 p1[0x1A - 0xC]; u8 unk1A; u8 p2[0x17C - 0x1B]; s32 unk17C; u8 p3[0x188 - 0x180]; Sub188 *unk188; } Gs;
typedef struct { u8 p[0x2A]; u8 unk2A; } G2;
extern Gs *D_03000A18;
extern Obj *D_030032B8;
extern s32 D_03003D24[4];
extern G2 *D_03003D38;
extern void sub_08003474(Obj *);
extern Obj *sub_08003528(Vec3 *);
extern void sub_0800947C(Obj *, Vec3 *, Vec3 *, u8 *);
extern void sub_080115E8(void *, s32);
extern void sub_0801835C(s32, s32, s32);
extern s32 func_0801A324(double);

static inline void SetAnim(Obj *o, void *spr, s32 id)
{
    o->anim = id;
    sub_080115E8(spr, D_03000A18->unk17C + D_03000A18->unk188->unk11C);
}

static inline void Project(Obj *o, Vec3 *t)
{
    s32 x = t->x;
    s32 z = t->z;
    s32 sx = (z + x) * 2;
    s32 sy = x - z + t->y;
    o->unkC = sx >> 8;
    o->unk10 = sy >> 8;
}

/* Moves an object by its velocity, lets it ride its parent, applies gravity and
   bounce, and checks whether it lands inside the screen-space window. */
void sub_080045C4(Obj *obj)
{
    u32 flags;
    u32 attached;
    u8 onGround;

    obj->pos.x += obj->vel.x;
    obj->pos.y += obj->vel.y;
    obj->pos.z += obj->vel.z;
    if (obj->parent != 0 && (obj->unk64 & 0x2000000)) {
        obj->pos.x += obj->parent->vel.x;
        obj->pos.y += obj->parent->vel.y;
        obj->pos.z += obj->parent->vel.z;
    }
    if (obj->prev.x == obj->pos.x && obj->prev.y == obj->pos.y && obj->prev.z == obj->pos.z
        && !(obj->unk64 & 0x2000000) && obj->unk139 == 0) {
        obj->unk131 = 0;
        obj->unk139 = 0;
        return;
    }
    if (obj->unkD0 != 0)
        sub_0800947C(obj, &obj->prev, &obj->pos, obj->unkBC + 0x10);
    else
        obj->prev = obj->pos;
    onGround = obj->unk12F;
    flags = obj->unk64;
    if (onGround == 0 && (flags & 0x10000) && obj->unkD0 != 0)
        obj->vel.y = func_0801A324(obj->vel.y * 51.2);
    attached = flags & 0x2000000;
    if (attached) {
        s32 t = obj->vel.x / 2;
        obj->vel.x = t + t / 2;
        t = obj->vel.z / 2;
        obj->vel.z = t + t / 2;
    }
    if (D_03003D38->unk2A != 0 && obj->unk12F != 0 && obj->unk60 == 0 && !(flags & 0x10000002) && obj->unkD0 != 0) {
        if (!attached) {
            Vec3 t = obj->prev;
            Project(obj, &t);
            if (obj->unkBC != 0) {
                obj->unkC -= obj->unkBC[0];
                obj->unk10 -= obj->unkBC[1];
            }
            if (obj->unkC >= D_03003D24[0] && obj->unkC <= D_03003D24[2]
                && obj->unk10 >= D_03003D24[1] && obj->unk10 <= D_03003D24[3]) {
                obj->unk68 &= ~0x300;
                obj->unk133 = 0;
                SetAnim(obj, obj->subE4, 0x47);
                obj->vel.z = 0;
                obj->vel.y = 0;
                obj->vel.x = 0;
            } else {
                sub_08003474(obj);
            }
        } else if (!(D_03000A18->unk8 & 4)) {
            obj->unk64 = flags & ~0x200;
            if (D_03000A18->unk1A == 5) {
                Obj *n;
                Obj *old;
                obj->unk118 = 0;
                sub_0801835C(0x22, 0x3F, 0);
                n = sub_08003528(&obj->prev);
                old = D_030032B8;
                D_030032B8 = n;
                SetAnim(n, n->subE4, 0x47);
                D_030032B8 = old;
            } else {
                Obj *n;
                Obj *old;
                sub_0801835C(0x22, 0x3F, 0);
                n = sub_08003528(&obj->prev);
                old = D_030032B8;
                D_030032B8 = n;
                SetAnim(n, n->subE4, 0x47);
                D_030032B8 = old;
                sub_0800CB00(obj);
                obj->vel.z = 0;
                obj->vel.y = 0;
                obj->vel.x = 0;
                obj->unkD0 = 0;
            }
        }
        obj->unk64 |= 2;
    }
}
