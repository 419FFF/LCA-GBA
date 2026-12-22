#include "common.h"

struct N {
    u8 p0[0x30]; s32 f30;
    u8 p1[0x68]; struct N *f9c; struct N *a0; struct N *a4; u8 pa8[4]; struct N *next; struct N *prev;
    u8 pb4[0x1C]; s32 d0;
    u8 pd4[0x56]; u8 f12a; u8 linked;
};
extern struct N *D_030032BC;
extern u16 D_03003D1A;
s32 sub_0801A324(double);

static inline void Unlink(struct N *n)
{
    u8 *addr;
    u8 *flag;
    struct N **addr2;
    struct N **back;
    u32 linked;

    addr = &n->linked;
    linked = *addr;
    flag = addr;
    if (linked)
    {
        struct N **pp;
        addr2 = &n->prev;
        pp = (struct N **)*addr2;
        back = addr2;
        if (pp) pp = (struct N **)((u8 *)pp + 0xAC);
        else pp = &D_030032BC;
        *pp = n->next;
        if (n->next)
            n->next->prev = *back;
        *flag = 0;
        D_03003D1A--;
    }
}

void sub_08003474(struct N *n)
{
    if (n == 0)
        return;
    n->f12a = 1;
    Unlink(n);
    n->d0 = 0;
    if (n->a4 != 0)
    {
        struct N *t;
        n->a4->a0 = 0;
        t = n->a4;
        t->f30 = sub_0801A324((double)t->f30 * 51.2);
    }
    if (n->a0 != 0)
        n->a0->a4 = 0;
    if (n->f9c != 0)
        sub_08003474(n->f9c);
}
