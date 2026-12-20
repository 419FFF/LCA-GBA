#include "common.h"

typedef struct { s32 a, b; } V2;
typedef struct { u16 f0; s16 f2; s16 f4; u8 f6; u8 f7; void (*fn)(void); } T;
typedef struct {
    u8 pad[0x24]; s32 f24; u8 p2[0x44-0x28]; s32 f44; s32 f48; u8 p3[0x6C-0x4C]; s32 f6c; s32 f70;
    u8 p4[0x100-0x74]; u16 f100; u8 p5[0x128-0x102]; u8 f128; u8 p6[0x138-0x129]; u8 f138;
} O;
extern void sub_0800AFB4(void);
extern void sub_0800B198(void);
extern O *sub_08003528(s32);
extern void sub_0800B288(V2 *, O *);
extern void sub_08004924(O *, void (*)(void));
extern u8 D_03005EDE;
extern s32 *D_030001C4;
extern O *D_03003E4C[];
extern u8 D_03003E48;
extern T D_08030FA0[];

void sub_0800B314(void) {
    u8 idx = D_03005EDE - 0x40;
    if (D_030001C4[D_03005EDE] != 0 && D_03003E4C[idx] == 0) {
        V2 v, w;
        O *o = sub_08003528(0);
        s32 b;
        sub_0800B288(&v, o);
        w = v;
        o->f138 |= 4;
        o->f128 = D_08030FA0[idx].f6;
        o->f70 = D_08030FA0[idx].f0;
        o->f100 = D_03005EDE;
        o->f44 = D_08030FA0[idx].f2;
        b = D_08030FA0[idx].f4;
        o->f48 = b;
        if (D_08030FA0[idx].fn == sub_0800AFB4) {
            o->f6c = w.a;
            o->f24 = b + w.b;
        } else if (D_08030FA0[idx].fn == sub_0800B198) {
            o->f24 = D_03003E48 + b;
            D_03003E48 -= 0x20;
            if (D_03003E48 == 0x18) D_03003E48 = 0x78;
        }
        sub_08004924(o, D_08030FA0[idx].fn);
        D_03003E4C[idx] = o;
    }
    D_03005EDE++;
    if (D_03005EDE == 0x58) D_03005EDE = 0x40;
}
