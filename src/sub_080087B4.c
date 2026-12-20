#include "common.h"

typedef struct { s32 a, b, c; } Triple;
struct P { u8 pad[0x20]; Triple t; u8 pad2[0x9C]; struct Q *q; u8 pad3[0x68]; u8 f; };
struct Q { u8 pad[0xC]; Triple t; };
struct R { u8 pad[0x5C]; Triple t; };
extern struct P *D_030032B8;
extern struct R *D_03000A18;
void sub_080087B4(void) {
    if (D_030032B8->f) {
        D_03000A18->t = D_030032B8->q->t;
    } else {
        D_03000A18->t = D_030032B8->t;
    }
}
