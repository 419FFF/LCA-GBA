#include "common.h"

struct M;
struct E { u16 flags; u16 pad; u8 *f4; void (*fn)(void); struct M *next; u32 pad2; };
struct M { u8 p[0xC]; struct E *ents; u8 cnt; };
extern struct M *D_0300410C;
extern struct M D_03006074, D_0300609C;
extern s8 D_03004110;
extern u16 D_030009D0;
extern u32 D_030009D8;
extern u16 D_03005F90;
extern u8 D_03005F94;
extern u8 D_08033CA0[], D_08033CC0[];
extern s32 sub_08000D58(s32);
extern void sub_0801835C(s32, s32, s32);
extern void sub_0801AF24(void *, void *, ...);
extern void sub_08019370(void (*)(void));
void sub_0801321C(void) {
    struct E *e;
    if (D_0300410C == &D_0300609C) {
        D_030009D0 = D_030009D0 & 8;
        if (D_030009D0 != 0) {
            if (D_03005F90 == 0) {
                sub_0801835C(0x38, 0x3F, 0);
                D_03005F90 = 0x3C;
                goto l4;
            }
            goto l5;
        }
    }
l4:
    if (D_03005F90 != 0) {
l5:
        if (D_030009D8 & 8) {
            u8 *b = D_0300410C->ents->f4;
            sub_0801AF24(b, D_08033CA0, sub_08000D58(0x15));
        } else {
            sub_0801AF24(D_0300410C->ents->f4, D_08033CC0);
        }
        D_03005F90--;
        if (D_03005F90 == 0) {
            D_03005F94 = 1;
            D_0300410C = &D_03006074;
        }
        return;
    }
    if ((D_030009D0 & 0x30) && (D_0300410C->ents[D_03004110].flags & 1)) {
        sub_0801835C(0x1E, 0x3F, 0);
        if (D_0300410C->ents[D_03004110].fn != 0)
            sub_08019370(D_0300410C->ents[D_03004110].fn);
    }
    if (D_0300410C->cnt > 1) {
        if (D_030009D0 & 0x40) {
            sub_0801835C(0x1E, 0x3F, 0);
            if (D_03004110 != 0) D_03004110--;
        }
        if (D_030009D0 & 0x80) {
            sub_0801835C(0x1E, 0x3F, 0);
            if (D_03004110 < D_0300410C->cnt - 1) D_03004110++;
        }
    }
    if ((D_030009D0 & 1) && (sub_0801835C(0x38, 0x3F, 0), D_0300410C->ents != 0)) {
        e = (struct E *)((u8 *)(D_03004110 * 20) + (u32)D_0300410C->ents);
        if (e->flags & 2) {
            D_0300410C = e->next;
            D_03005F94 = 1;
            D_03004110 = 0;
            return;
        }
        if (((e->flags & 1) || (e->flags & 8)) && e->fn != 0)
            e->fn();
    } else if (D_030009D0 & 2) {
        if (D_0300410C == &D_03006074) {
            D_03005F94 = 1;
            D_0300410C = &D_0300609C;
            D_03004110 = 0;
            return;
        }
        D_03005F94 = 1;
        D_0300410C = &D_03006074;
        D_03005F90 = 0;
        D_03004110 = 0;
    }
}
