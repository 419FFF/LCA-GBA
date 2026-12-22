#include "common.h"

typedef struct Chunk { u32 prev_size; u32 size; struct Chunk *fd; struct Chunk *bk; } Chunk;
extern Chunk D_0300685C;                /* av_: bin headers; its first size field is the bin bitmap */
extern Chunk D_03006864;                /* last_remainder bin */
extern u32 D_03006C64, D_03006C68;      /* __malloc_trim_threshold, __malloc_top_pad */
extern void sub_0801D420(void *, u32);  /* _malloc_trim_r */
extern void sub_0801DEE4(void);         /* __malloc_lock */
extern void sub_0801DEE8(void *);       /* __malloc_unlock */
#define PREV_INUSE 1
#define SIZE_SZ_2 8
#define BIN(i) ((Chunk *)((u8 *)&D_0300685C + (i) * 8))
#define CHUNK_AT(p, off) ((Chunk *)((u8 *)(p) + (off)))
#define MARK_BIN(i) (D_0300685C.size |= 1 << ((i) / 4))

/* newlib's _free_r: frees a block, merging it with free neighbours and filing the result in a bin. */
void sub_0801D260(void *reent, void *mem) {
    Chunk *p, *next;
    u32 size, nextsize, head;
    s32 idx;
    Chunk *av;
    s32 islr;
    Chunk *fwd, *bck, *link;
    if (mem == 0) return;
    sub_0801DEE4();
    p = (Chunk *)((u8 *)mem - SIZE_SZ_2);
    head = p->size;
    size = head & ~PREV_INUSE;
    next = CHUNK_AT(p, size);
    nextsize = next->size & ~3;
    av = &D_0300685C;
    /* merge into the top chunk */
    if (next == av->fd) {
        size += nextsize;
        if (!(head & PREV_INUSE)) {
            u32 prevsize = p->prev_size;
            p = (Chunk *)((u8 *)p - prevsize);
            size += prevsize;
            bck = p->bk;
            fwd = p->fd;
            fwd->bk = bck;
            bck->fd = fwd;
        }
        p->size = size | PREV_INUSE;
        av->fd = p;
        if (size >= D_03006C64) sub_0801D420(reent, D_03006C68);
        sub_0801DEE8(reent);
        return;
    }
    next->size = nextsize;
    islr = 0;
    if (!(head & PREV_INUSE)) {
        u32 prevsize = p->prev_size;
        p = (Chunk *)((u8 *)p - prevsize);
        size += prevsize;
        link = p->fd;
        if (link == (Chunk *)((u8 *)av + 8)) {
            islr = 1;
        } else {
            bck = p->bk;
            fwd = link;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    if (!(CHUNK_AT(next, nextsize)->size & PREV_INUSE)) {
        size += nextsize;
        link = next->fd;
        if (islr == 0 && link == &D_03006864) {
            islr = 1;
            link->bk = p;
            link->fd = p;
            p->bk = link;
            p->fd = link;
        } else {
            bck = next->bk;
            fwd = link;
            fwd->bk = bck;
            bck->fd = fwd;
        }
    }
    p->size = size | PREV_INUSE;
    *(u32 *)((u8 *)p + size) = size;
    if (islr == 0) {
        if (size <= 0x1FF) {
            idx = size >> 3;
            MARK_BIN(idx);
            bck = BIN(idx);
            fwd = bck->fd;
        } else {
            u32 t = size >> 9;
            if (t == 0) idx = size >> 3;
            else if (t <= 4) idx = (size >> 6) + 0x38;
            else if (t <= 0x14) idx = t + 0x5B;
            else if (t <= 0x54) idx = (size >> 12) + 0x6E;
            else if (t <= 0xAA * 2) idx = (size >> 15) + 0x77;
            else if (t <= 0x554) idx = (size >> 18) + 0x7C;
            else idx = 0x7E;
            bck = BIN(idx);
            fwd = bck->fd;
            if (fwd == bck) {
                MARK_BIN(idx);
            } else {
                /* large bins are kept sorted by size */
                while (fwd != bck && size < (fwd->size & ~3U))
                    fwd = fwd->fd;
                bck = fwd->bk;
            }
        }
        p->bk = bck;
        p->fd = fwd;
        bck->fd = p;
        fwd->bk = p;
    }
    sub_0801DEE8(reent);
}
