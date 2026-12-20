#include "common.h"

struct Ch { s32 prev; s32 size; };
struct Av { s32 pad[2]; struct Ch *top; };
extern struct Av D_0300685C;
extern s32 D_03006C6C;
extern s32 D_03006C78;
extern void sub_0801DEE4(void);
extern void sub_0801DEE8(s32);
extern s32 sub_0801E800(s32, s32);
extern s32 sub_08019558(s32, s32);
s32 sub_0801D420(s32 a, s32 pad)
{
    s32 top_size, cur, pagesz, extra;
    struct Ch *top;
    struct Av *arena;
    sub_0801DEE4();
    arena = &D_0300685C;
    top_size = arena->top->size & ~3;
    pad = top_size - pad;
    pagesz = 4096;
    pad += 0xFEF;
    extra = (sub_08019558(pad, pagesz) - 1) << 12;
    if (extra < pagesz)
        goto fail;
    cur = sub_0801E800(a, 0);
    if (cur != (s32)arena->top + top_size)
        goto fail;
    if (sub_0801E800(a, -extra) != -1)
        goto success;
    cur = sub_0801E800(a, 0);
    top = arena->top;
    top_size = cur - (s32)top;
    if (top_size > 15) {
        D_03006C78 = cur - D_03006C6C;
        top->size = top_size | 1;
    }
fail:
    sub_0801DEE8(a);
    return 0;
success:
    arena->top->size = (top_size - extra) | 1;
    D_03006C78 -= extra;
    sub_0801DEE8(a);
    return 1;
}
