#include "common.h"

typedef struct B { struct B *next; } B;
typedef struct { u8 pad[0x48]; B *p5s; } R;
extern s32 D_0840A778[];
extern B *sub_0801DF5C(R *, B *, s32, s32);
extern B *sub_0801E154(R *, s32);
extern B *sub_0801E168(R *, B *, B *);
extern void sub_0801DF44(R *, B *);

B *sub_0801E2D4(R *r, B *b, s32 k)
{
    B *p5, *p51, *t;
    s32 i;
    if ((i = k & 3) != 0)
        b = sub_0801DF5C(r, b, D_0840A778[i - 1], 0);
    if (!(k >>= 2))
        return b;
    if (!(p5 = r->p5s)) {
        p51 = p5;
        p5 = r->p5s = sub_0801E154(r, 0x271);
        p5->next = p51;
    }
    for (;;) {
        if (k & 1) {
            t = sub_0801E168(r, b, p5);
            sub_0801DF44(r, b);
            b = t;
        }
        if (!(k >>= 1))
            break;
        if (!(p51 = p5->next)) {
            p51 = sub_0801E168(r, p5, p5);
            p5->next = p51;
            p51->next = 0;
        }
        p5 = p51;
    }
    return b;
}
