#include "common.h"

struct Ent { u16 off; u16 off2; };
struct S {
    u8 *base; struct Ent *tbl; u8 *cur; s32 c; s32 d; u8 e; u8 f;
};
struct Op { void (*fn)(u8 *); u8 pad[0x44]; };
extern struct Op D_0803158C[];
extern s32 *D_03004078;
extern u8 D_0300407C;

void sub_080114AC(struct S *s, s32 flag) {
    if ((u8)flag) {
        u8 *p;
        u8 op;
        u8 t = s->e;
        p = s->base + s->tbl[t].off;
        s->cur = s->base + s->tbl[t].off2;
        s->c = s->d;
        s->d = 0;
        s->e = s->f;
        s->f = t;
        D_0300407C = 1;
        op = *p++;
        while (op != 0) {
            D_0803158C[op].fn(p);
            p += D_03004078[op];
            op = *p++;
        }
    } else {
        s32 tmp;
        u8 t2;
        s->cur = s->base + s->tbl[s->e].off2;
        tmp = s->c;
        t2 = s->e;
        s->c = s->d;
        s->d = tmp;
        s->e = s->f;
        s->f = t2;
        D_0300407C = 1;
    }
}
