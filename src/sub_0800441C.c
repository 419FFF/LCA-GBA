#include "common.h"

typedef struct { u8 pad[0x38]; s32 x; s32 y; u8 pad2[0x17C-0x40]; s32 f17C; s32 *f180; } G;
extern G *D_03000A18;
extern s32 D_0801F548[];
typedef struct {
    u8 pad[0xD0]; u8 *fD0;
    u8 pad1[0x102 - 0xD4]; u16 f102;
    u8 pad2[0x12C - 0x104]; u8 f12C; u8 f12D; u8 f12E; u8 pad3[3]; u8 f132; u8 pad4[4]; u8 f137; u8 pad5[4]; u8 f13C; u8 pad6; s8 f13E;
} P;
typedef struct { s32 x, y, z; } V;
extern u16 sub_0800AC20(u32 **);
extern void sub_0801835C(u8, u8, s32);
#define W(o, off) (*(s32 *)((u8 *)(o) + (off)))

void sub_0800441C(void *a) {
    P *o = (P *)a;
    u8 *sp;
    u32 t8, t6, r2;
    u32 idx;
    V v;
    sp = o->fD0;
    t8 = o->f102 >> 8;
    o->f132 = 0;
    o->f137 = 0;
    if (o->f13E >= o->f12D) {
        o->f13E = 0;
    } else if (o->f13E < 0) {
        o->f13E = o->f12D - 1;
    }
    sp = sp + (o->f12C * 8 + 0x28) * o->f13E;
    W(o, 0xBC) = (s32)(sp + o->f12C * 8);
    sp = sp + (o->f102 >> 8) * 8;
    idx = sub_0800AC20((u32 **)&sp) << 16;
    W(o, 0xCC) = D_03000A18->f17C + ((s32 *)D_03000A18->f180)[0 + (idx >> 16)];
    r2 = sub_0800AC20((u32 **)&sp);
    W(o, 0x68) = W(o, 0x68) & 0xCFFFFFFF;
    W(o, 0x68) = W(o, 0x68) | *(u32 *)sp;
    o->f102 = o->f102 + o->f12E;
    t6 = (u16)o->f102 >> 8;
    if (t8 != t6) {
        if (r2 & 1) {
            if (o->f13C != 0xFF) {
                u8 snd = o->f13C;
                s32 a, d, c;
                v.x = W(o, 0xC) - D_03000A18->x;
                v.z = W(o, 0x10) - D_03000A18->y;
                a = v.x - D_0801F548[0];
                if (a < 0) a = -a;
                d = v.z - D_0801F548[2];
                if (d < 0) d = -d;
                c = (a + d) >> 2;
                if (c > 0x3F) c = 0x3F;
                sub_0801835C(snd, 0x3F - c, 0);
            }
            o->f137 = 1;
        }
        if (t6 >= o->f12C) {
            o->f132 = 1;
            if (W(o, 0x64) & 1)
                o->f102 = 0;
            else
                o->f102 = (o->f12C - 1) << 8;
        }
    }
}
