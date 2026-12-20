#include "common.h"

typedef struct Obj Obj;
struct Obj {
    u8 pad0[0x20];
    s32 x20;
    s32 x24;
    u8 pad28[0x68 - 0x28];
    u32 x68;
    u8 pad6c[4];
    s32 x70;
    u8 pad74[0x9C - 0x74];
    Obj *x9C;
    u8 padA0[0x100 - 0xA0];
    u16 x100;
    u8 pad102[0x112 - 0x102];
    u16 x112;
    u8 pad114[0x127 - 0x114];
    u8 x127;
    u8 x128;
    u8 pad129[0x133 - 0x129];
    u8 x133;
    u8 pad134[4];
    u8 x138;
};
extern s32 sub_08019558(s32, s32);
extern s32 sub_080195D0(s32, s32);
extern Obj *sub_08003528(s32);
extern void sub_0800431C(Obj *, s32, s32);
extern struct { s32 pad; s32 x4; } *D_030001C8;
extern u8 D_03003E44;
extern s16 D_0801F058[];

void sub_0800B5B4(Obj *o) {
    s32 v = sub_08019558(D_030001C8->x4, 600);
    Obj *t;
    if (o->x127 != 0) {
        o->x20 = 0xDE;
        o->x24 = 0x14;
        o->x128 = 0xD;
        o->x133 = 1;
        o->x68 |= 0x300;
        t = sub_08003528(0);
        o->x9C = t;
        t->x20 = 0xE8;
        t->x24 = 0x14;
        t->x128 = 0xD;
        o->x9C->x138 |= 4;
        o->x9C->x133 = 1;
        o->x9C->x68 |= 0x300;
        D_03003E44 = v;
    }
    if (D_03003E44 != v) o->x70 = 1;
    if (o->x70 != 0) {
        o->x112 = 0x100 - D_0801F058[(u8)o->x100] / 2;
        o->x100 += 0xC;
        if (o->x100 > 0x7F) {
            o->x70 = 0;
            o->x100 = 0;
        }
        o->x9C->x112 = o->x112;
    } else {
        o->x9C->x112 = 0x100;
        o->x112 = 0x100;
    }
    sub_0800431C(o, sub_080195D0(sub_08019558(v, 10), 10) + 0x1D7, 0);
    sub_0800431C(o->x9C, sub_080195D0(v, 10) + 0x1D7, 0);
}
