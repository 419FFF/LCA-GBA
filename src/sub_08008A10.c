#include "common.h"

struct S { u8 pad[0x64]; u32 f64; };
extern struct S *D_030032B8;
extern void sub_08004934(struct S *, void *);
extern void sub_08004FDC(void);
extern void sub_08006404(void);
void sub_08008A10(u8 *o) {
    switch (o[0]) {
    case 0:
        sub_08004934(D_030032B8, 0);
        break;
    case 1:
        sub_08004934(D_030032B8, sub_08004FDC);
        break;
    case 2:
        sub_08004934(D_030032B8, sub_08006404);
        break;
    default:
        sub_08004934(D_030032B8, 0);
        break;
    }
    if (o[1] != 0)
        D_030032B8->f64 |= 0x80000000;
}
