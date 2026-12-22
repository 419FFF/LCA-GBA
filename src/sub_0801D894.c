#include "common.h"

typedef struct malloc_chunk { u32 prev_size; u32 size; struct malloc_chunk *fd; struct malloc_chunk *bk; } *mchunkptr;
extern mchunkptr D_0300685C[];  /* bin headers (av_) */
extern u32 D_03006C68;          /* top_pad */
extern char *D_03006C6C;        /* sbrk_base */
extern u32 D_03006C70;          /* max_sbrked_mem */
extern u32 D_03006C74;          /* max_total_mem */
extern u32 D_03006C78;          /* sbrked_mem */
extern char *sub_0801E800(void *, int);     /* _sbrk_r */
extern void sub_0801D260(void *, void *);   /* _free_r */
#define top (D_0300685C[2])
#define initial_top ((mchunkptr)D_0300685C)
#define chunksize(p) ((p)->size & ~3)
#define chunk_at_offset(p, s) ((mchunkptr)(((char *)(p)) + (s)))
#define set_head(p, s) ((p)->size = (s))

/* newlib's malloc_extend_top: gets more memory from sbrk so that the top chunk can hold nb bytes. */
void sub_0801D894(void *reent, u32 nb)
{
    char *brk;
    int sbrk_size;
    u32 front_misalign;
    int correction;
    char *new_brk;
    u32 top_size;
    mchunkptr old_top = top;
    u32 old_top_size = chunksize(old_top);
    char *old_end = (char *)(chunk_at_offset(old_top, old_top_size));
    u32 pagesz = 4096;

    sbrk_size = nb + D_03006C68 + 16;
    if (D_03006C6C != (char *)(-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);
    brk = sub_0801E800(reent, sbrk_size);
    if (brk == (char *)(-1) || (brk < old_end && old_top != initial_top))
        return;
    D_03006C78 += sbrk_size;
    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        set_head(top, top_size | 1);
    } else {
        if (D_03006C6C == (char *)(-1))
            D_03006C6C = brk;
        else
            D_03006C78 += brk - (char *)old_end;
        front_misalign = (u32)(brk + 8) & 7;
        if (front_misalign > 0) {
            correction = 8 - front_misalign;
            brk += correction;
        } else
            correction = 0;
        correction += pagesz - ((u32)(brk + sbrk_size) & (pagesz - 1));
        new_brk = sub_0801E800(reent, correction);
        if (new_brk == (char *)(-1))
            return;
        D_03006C78 += correction;
        top = (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        set_head(top, top_size | 1);
        if (old_top != initial_top) {
            if (old_top_size < 16) {
                set_head(top, 1);
                return;
            }
            old_top_size = (old_top_size - 12) & ~7;
            old_top->size = (old_top->size & 1) | old_top_size;
            chunk_at_offset(old_top, old_top_size)->size = 4 | 1;
            chunk_at_offset(old_top, old_top_size + 4)->size = 4 | 1;
            if (old_top_size >= 16)
                sub_0801D260(reent, (char *)old_top + 8);
        }
    }
    if (D_03006C78 > D_03006C70)
        D_03006C70 = D_03006C78;
    if (D_03006C78 > D_03006C74)
        D_03006C74 = D_03006C78;
}
