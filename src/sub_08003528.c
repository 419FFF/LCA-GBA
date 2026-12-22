#include "common.h"

typedef struct { s32 x, y, z; } V3;
typedef struct Obj Obj;
struct Obj {
    V3 a; s32 sx; s32 sy; V3 b; V3 c; u8 pad2c[0x60 - 0x2c]; s32 f60; u32 f64; u8 pad68[0x74 - 0x68]; s32 f74;
    u8 pad78[0x80 - 0x78]; s32 f80; u8 pad84[0x94 - 0x84]; Obj *f94; Obj *f98; u8 pad9c[0xAC - 0x9C];
    Obj *fAC; Obj *fB0; u8 padB4[0xBC - 0xB4]; u8 *fBC; u8 padC0[0x11F - 0xC0]; s8 f11F; s8 f120; u8 f121;
    u8 f122; u8 pad123[0x127 - 0x123]; u8 f127; u8 pad128[0x12B - 0x128]; u8 f12B; u8 pad12c[0x134 - 0x12C];
    u8 f134; u8 pad135[0x139 - 0x135]; u8 f139; u8 f13A; u8 pad13b[0x140 - 0x13B];
};
typedef struct { u8 pad[0xC]; u32 fC; u8 pad2[0xA]; u8 f1A; } G;
extern s16 D_03003D18;
extern u16 D_03003D1A;
extern u16 D_030032B4;
extern Obj *D_03003518[];
extern Obj D_030033D8;
extern Obj *D_030032B0;
extern Obj *D_030032BC;
extern G *D_03000A18;
extern s32 D_0801F564[];
extern void sub_08019350(const void *, void *, u32);
extern void *sub_0801AE94(void *, int, u32);
extern s32 sub_0800ADC8(s32, s32);

static inline void Fill(void *dst, u32 size)
{
    vu32 tmp = 0;
    sub_08019350((void *)&tmp, dst, 0x01000000 | (size / 4));
}

static inline void Clear(void *dst, u32 size)
{
    sub_0801AE94(dst, 0, size);
}

static inline void AddActive(Obj *o)
{
    if (o->f12B == 0) {
        o->fAC = D_030032BC;
        D_030032BC = o;
        o->fB0 = NULL;
        if (o->fAC != NULL)
            o->fAC->fB0 = o;
        o->f13A = 0;
        o->f12B = 1;
        D_03003D1A++;
    }
}

static inline void Project(Obj *o)
{
    V3 t = o->c;
    s32 x = t.x;
    o->sx = (t.z + x) * 2;
    o->sy = t.x - t.z + t.y;
    o->sx >>= 8;
    o->sy >>= 8;
}

Obj *sub_08003528(V3 *arg)
{
    Obj *o;

    if (D_03003D18 > 0) {
        o = D_03003518[D_03003D18];
        D_03003D18--;
        Fill(o, sizeof(Obj));
    } else {
        o = &D_030033D8;
        Clear(o, sizeof(Obj));
    }
    if (o == NULL)
        return NULL;
    o->f98 = D_030032B0;
    D_030032B0 = o;
    o->f94 = NULL;
    if (o->f98 != NULL)
        o->f98->f94 = o;
    if (arg != NULL) {
        o->a = *arg;
        o->b = o->a;
        o->c = o->b;
    }
    o->f127 = 1;
    o->f139 = 1;
    o->f64 |= 0x40110000;
    o->f74 = D_0801F564[5];
    o->f80 = -1;
    o->f122 = 1;
    o->f134 = 1;
    o->f121 = 0xFF;
    o->f11F = -1;
    o->f120 = -1;
    o->f60 = sub_0800ADC8(o->c.x, o->c.z);
    if (D_03000A18->f1A == 5) {
        AddActive(o);
        o->f64 = (o->f64 & 0xFFEFFFFF) | 0x400000;
    } else if (!(D_03000A18->fC & 0x80)) {
        AddActive(o);
    }
    Project(o);
    if (o->fBC != NULL) {
        o->sx -= o->fBC[0];
        o->sy -= o->fBC[1];
    }
    D_030032B4++;
    return o;
}
