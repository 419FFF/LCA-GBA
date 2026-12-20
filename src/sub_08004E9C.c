#include "common.h"

typedef struct { s32 x, y, z; } V;
typedef struct {
    u8 p0[0x14]; V v14; s32 s20; s32 s24; s32 s28; s32 s2C, s30, s34;
    u8 p38[0xC]; s32 s44, s48, s4C, s50; u8 p54[0x10]; u32 flags;
    u8 p68[0x60]; V *tab; u8 p_cc[0x68]; u8 max; u8 idx; u8 b136; u8 p137[7]; s8 mode;
} O;
extern s32 sub_08004D8C(O *, V *);

void sub_08004E9C(O *o) {
    V sp;
    s32 r5 = o->s50;
    if (r5 == 0) {
        if (o->b136 == 0) o->flags |= 0x80000;
        o->idx++;
        if (o->idx >= o->max) {
            o->flags |= 0x40000;
            o->idx = r5;
        }
        sp = o->tab[o->idx];
        o->s50 = sub_08004D8C(o, &sp);
        o->s34 = r5;
        o->s30 = r5;
        o->s2C = r5;
        return;
    }
    sp = o->tab[o->idx];
    switch (o->mode) {
    case 0:
        o->s44 = 0;
        if (o->s28 >= sp.z) o->s4C = 0;
        break;
    case 1:
        o->s4C = 0;
        if (o->s20 >= sp.x) o->s44 = 0;
        break;
    case 2:
        o->s44 = 0;
        if (o->s28 <= sp.z) o->s4C = 0;
        break;
    case 3:
        o->s4C = 0;
        if (o->s20 <= sp.x) o->s44 = 0;
        break;
    }
    o->s4C = 0;
    if (o->s44 == 0) {
        o->flags |= 0x20000;
        o->v14 = o->tab[o->idx];
        o->s4C = 0;
        o->s48 = 0;
        o->s44 = 0;
        o->s50 = -1;
    }
    o->s2C = o->s44;
    o->s30 = o->s48;
    o->s34 = o->s4C;
}
