#include "common.h"

typedef struct { u16 a; u16 b; } E;
typedef struct { u8 n; u8 lo; u8 hi; u8 lim; E e[1]; } T;
typedef struct { u32 cur; u32 i0; u32 i1; u32 val; } S;
s32 sub_08019358(s32, s32);
void sub_08017B70(u32 flags, T *t, S *s)
{
    s32 dx;
    u32 i0 = s->i0;
    u32 i1 = s->i1;
    u32 cur = s->cur;
    dx = i0 - i1;
    if (dx != 0) {
        s32 d, dy, tmp, q;
        u32 p = (u32)t + i0 * 4;
        d = ((T *)p)->e[0].a;
        dx = cur - d;
        tmp = t->e[i1].a;
        d = tmp - d;
        dy = t->e[i1].b;
        tmp = ((T *)p)->e[0].b;
        dy -= tmp;
        q = sub_08019358(dx * dy, d);
        p = ((T *)p)->e[0].b;
        dy = p + q;
        s->val = dy;
    } else
        s->val = t->e[i1].b;
    cur++;
    if (cur >= t->e[i1].a) {
        i0 = i1;
        i1++;
        if (t->lo != 0xFF && !(flags & 4) && i1 > t->lo) {
            i1 = t->lo;
            i0 = i1;
            cur = t->e[i0].a;
        } else if (t->hi != 0xFF && i1 > t->lim) {
            i1 = t->hi;
            i0 = i1;
            if (i1 != t->lim)
                i1++;
            cur = t->e[i0].a;
        } else if (i1 >= t->n) {
            i1--;
            cur--;
        }
    }
    s->i0 = i0;
    s->i1 = i1;
    s->cur = cur;
}
