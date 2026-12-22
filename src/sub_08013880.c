#include "common.h"

typedef struct { u8 pad[0x10]; u8 a; u8 b; u8 pad2[0x13]; s8 c; } P;
typedef struct { u8 pad0[4]; void *f4; u8 pad8[0x10]; void *f18; u8 pad1C[0x10]; void *f2C; } Q;
typedef struct { u8 pad[0xC]; Q *q; } R;
extern u8 D_030005CC[];
extern P *D_03000A18;
extern R *D_0300410C;
extern const u8 D_08033CA0[];
extern const u8 D_08033CA8[];
extern const u8 D_08033CCC[];
void sub_080006FC(void *, int, int, int, int);
int sub_08000D58(int);
void sub_0801AF24(void *, const u8 *, ...);
void sub_08013880(void)
{
    sub_0801AF24(D_030005CC, D_08033CA0, sub_08000D58(0x1A));
    sub_080006FC(D_030005CC, -1, 5, 0xF, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x1F));
    sub_080006FC(D_030005CC, -1, 7, 0xE, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x20));
    sub_080006FC(D_030005CC, -1, 9, 0xE, 0);
    sub_0801AF24(D_030005CC, D_08033CCC, sub_08000D58(0x21));
    sub_080006FC(D_030005CC, -1, 0xB, 0xE, 0);
    {
        void *win = D_0300410C->q->f4;
        const u8 *fmt = D_08033CA0;
        int s;
        if (D_03000A18->b)
            s = sub_08000D58(0x22);
        else
            s = sub_08000D58(0x23);
        sub_0801AF24(win, fmt, s);
    }
    {
        void *win = D_0300410C->q->f18;
        const u8 *fmt = D_08033CA0;
        int s;
        if (D_03000A18->a)
            s = sub_08000D58(0x24);
        else
            s = sub_08000D58(0x25);
        sub_0801AF24(win, fmt, s);
    }
    {
        void *win = D_0300410C->q->f2C;
        const u8 *fmt = D_08033CA0;
        int s;
        if (D_03000A18->c == 0)
            s = sub_08000D58(0x5C);
        else if (D_03000A18->c == 1)
            s = sub_08000D58(0x27);
        else
            s = sub_08000D58(0x26);
        sub_0801AF24(win, fmt, s);
    }
    {
        int v = sub_08000D58(0x2E);
        int t = sub_08000D58(0x2F);
        sub_0801AF24(D_030005CC, D_08033CA8, 0x23, v, 0x24, t);
    }
    sub_080006FC(D_030005CC, -1, 0xE, 0xE, 0);
}
