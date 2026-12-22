#include "common.h"

struct Q { int f[20]; };
struct R { int pad[3]; struct Q *q; };
extern struct R *D_0300410C;
extern u8 D_030005CC[];
extern u8 D_08033CA0[];
extern u8 D_08033CA8[];
extern int sub_08000D58(int);
extern void sub_0801AF24(void *, void *, ...);
extern void sub_080006FC(void *, int, int, int, int);
void DrawFourItemMenu(void) {
    sub_0801AF24((void *)D_0300410C->q->f[1], D_08033CA0, sub_08000D58(0x18));
    sub_0801AF24((void *)D_0300410C->q->f[6], D_08033CA0, sub_08000D58(0x19));
    sub_0801AF24((void *)D_0300410C->q->f[11], D_08033CA0, sub_08000D58(0x16));
    sub_0801AF24((void *)D_0300410C->q->f[16], D_08033CA0, sub_08000D58(0x1A));
    {
        int a = sub_08000D58(0x2E);
        sub_0801AF24(D_030005CC, D_08033CA8, 0x23, a, 0x24, sub_08000D58(0x2F));
    }
    sub_080006FC(D_030005CC, -1, 0xE, 0xE, 0);
}
