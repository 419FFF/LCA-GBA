#include "common.h"

typedef struct { u8 pad0[0x68]; u32 f68; u8 pad1[0x133-0x6C]; u8 f133; } SA;
typedef struct { u8 pad0[0xC]; u32 fC; u8 pad1[3]; u8 f13; } SB;
typedef struct { u8 pad[0x180]; s32 f180; } SC;
typedef struct {
    s32 x, y;
    s32 pad8[2];
    s32 f10;
    s32 f14, f18;
    s32 f1c;
    s32 px, py;
    u8 pad28[0x50-0x28];
    s32 f50;
    u8 pad54[0x70-0x54];
    s32 f70;
    u8 pad74[0x100-0x74];
    u16 f100;
    u8 pad102[0x112-0x102];
    u16 f112;
    u8 pad114[0x127-0x114];
    u8 f127;
    u8 f128;
} Obj;
extern SA *D_030032B8;
extern SB *D_03000A18;
extern SC *D_030001C4;
extern u16 D_03006554;
extern s16 D_0801F058[];
extern void sub_08003474(void *);
extern f64 sub_0801A2A8(s32);
extern s32 sub_0801A210(f64, f64);

void sub_0800BDCC(Obj *o) {
    s32 a, b;
    u8 z;
    s32 d[3];
    s32 t;
    if (o->f127 != 0) {
        o->f128 = 0xC;
        o->f112 = 0x100;
        D_030032B8->f133 = 1;
        D_030032B8->f68 |= 0x300;
    }
    a = o->x;
    o->px = a >> 8;
    b = o->y;
    o->py = b >> 8;
    z = D_03000A18->f13;
    if (z != 0) return;
    if (o->f70 == 2) {
        t = o->f112 + 0x20;
        o->f112 = t;
        if ((t << 16) > 0x02FF0000) {
            if (o->f50 == 2) {
                D_03000A18->fC |= 0x200;
                D_030001C4->f180 = 1;
            }
            sub_08003474(o);
        }
    } else if (o->f70 != 0) {
        o->f112 = 0x100 - (D_0801F058[(u8)o->f100] / 2);
        o->f100 += 6;
        if (o->f100 > 0x7F) {
            o->f100 = z;
            o->f70++;
        }
    } else {
        if (o->f100 == 0) {
            d[0] = (o->f14 - a) / 4;
            d[1] = (o->f18 - b) / 4;
            o->x = a + d[0];
            o->y = b + d[1];
            if (sub_0801A210(sub_0801A2A8(d[0] < 0 ? -d[0] : d[0]), 51.2) < 0)
                o->f70 = 1;
        } else {
            o->f100--;
        }
        o->f112 = 0x100;
    }
    if (D_03006554 == 0 && (D_03000A18->fC & 0x200))
        sub_08003474(o);
}
