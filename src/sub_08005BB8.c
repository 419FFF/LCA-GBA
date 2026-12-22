#include "common.h"

typedef struct { s32 x,y,z; } Vec3;
typedef struct { s32 w; Vec3 v; } Off;
typedef struct Obj { u8 pad0[0x20]; Vec3 pos; u8 pad2[0x64-0x2C]; u32 flags; u8 pad3[0xA8-0x68]; struct Obj *owner; u8 pad4[0xBC-0xAC]; Off *off; u8 pad5[0xE4-0xC0]; u8 sub[0x10A-0xE4]; u16 id; u8 pad6[0x137-0x10C]; u8 en; u8 pad7[6]; u8 b; } Obj;
extern Obj *sub_08003528(Vec3 *);
extern void *sub_0800493C(Obj *, u16);
extern void sub_080115E8(void *, void *);
extern Obj *D_030032B8;
void sub_08005BB8(Obj *p) {
    if (p->en) {
        Vec3 v = p->pos;
        Off *d;
        p->flags |= 0x20000;
        d = p->off;
        v.x += d->v.x; v.y += d->v.y; v.z += d->v.z;
        D_030032B8 = sub_08003528(&v);
        D_030032B8->b = p->b;
        D_030032B8->owner = p;
        sub_080115E8(D_030032B8->sub, sub_0800493C(D_030032B8, p->id));
        v = D_030032B8->owner->pos;
        D_030032B8 = p;
    }
}
