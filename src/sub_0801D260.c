#include "common.h"

typedef struct C { u32 prev; u32 head; struct C *fd; struct C *bk; } C;
extern C D_0300685C, D_03006864;
extern u32 D_03006C64, D_03006C68;
extern void sub_0801D420(void *, u32);
extern void sub_0801DEE4(void);
extern void sub_0801DEE8(void *);
#define BIN(i) ((C *)((u8 *)&D_0300685C + (i) * 8))

void sub_0801D260(void *a, void *mem) {
    C *p, *n;
    u32 size, nsize, h;
    s32 idx;
    C *arena;
    s32 flag;
    C *f, *b, *link;
    if (mem == 0) return;
    sub_0801DEE4();
    p = (C *)((u8 *)mem - 8);
    h = p->head;
    size = h & ~1;
    n = (C *)((u8 *)p + size);
    nsize = n->head & ~3;
    arena = &D_0300685C;
    if (n == arena->fd) {
        size += nsize;
        if (!(h & 1)) {
            u32 ps = p->prev;
            p = (C *)((u8 *)p - ps);
            size += ps;
            b = p->bk;
            f = p->fd;
            f->bk = b;
            b->fd = f;
        }
        p->head = size | 1;
        arena->fd = p;
        if (size >= D_03006C64) sub_0801D420(a, D_03006C68);
        sub_0801DEE8(a);
        return;
    }
    n->head = nsize;
    flag = 0;
    if (!(h & 1)) {
        u32 ps = p->prev;
        p = (C *)((u8 *)p - ps);
        size += ps;
        link = p->fd;
        if (link == (C *)((u8 *)arena + 8)) {
            flag = 1;
        } else {
            b = p->bk;
            f = link;
            f->bk = b;
            b->fd = f;
        }
    }
    if (!(((C *)((u8 *)n + nsize))->head & 1)) {
        size += nsize;
        link = n->fd;
        if (flag == 0 && link == &D_03006864) {
            flag = 1;
            link->bk = p;
            link->fd = p;
            p->bk = link;
            p->fd = link;
        } else {
            b = n->bk;
            f = link;
            f->bk = b;
            b->fd = f;
        }
    }
    p->head = size | 1;
    *(u32 *)((u8 *)p + size) = size;
    if (flag == 0) {
        if (size <= 0x1FF) {
            idx = size >> 3;
            D_0300685C.head |= 1 << (idx / 4);
            b = BIN(idx);
            f = b->fd;
        } else {
            u32 t = size >> 9;
            if (t == 0) idx = size >> 3;
            else if (t <= 4) idx = (size >> 6) + 0x38;
            else if (t <= 0x14) idx = t + 0x5B;
            else if (t <= 0x54) idx = (size >> 12) + 0x6E;
            else if (t <= 0xAA * 2) idx = (size >> 15) + 0x77;
            else if (t <= 0x554) idx = (size >> 18) + 0x7C;
            else idx = 0x7E;
            b = BIN(idx);
            f = b->fd;
            if (f == b) {
                D_0300685C.head |= 1 << (idx / 4);
            } else {
                while (f != b && size < (f->head & ~3U))
                    f = f->fd;
                b = f->bk;
            }
        }
        p->bk = b;
        p->fd = f;
        b->fd = p;
        f->bk = p;
    }
    sub_0801DEE8(a);
}
