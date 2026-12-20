#include "common.h"

typedef struct { u8 p[0x16C]; void *a; void *b; void *c; void *d; } Obj;
extern Obj *D_03000A18;
extern u8 D_0802B958[], D_0802C158[], D_0802C958[], D_0802D158[], D_0802D958[], D_0802E158[], D_0801F47A[];
extern void sub_0801F45C(void);
void sub_080004CC(u8 n) {
    switch (n) {
    case 0:
        D_03000A18->a = D_0802C158;
        D_03000A18->b = D_0802E158;
        D_03000A18->c = D_0802D958;
        D_03000A18->d = D_0801F47A;
        break;
    case 2:
        D_03000A18->a = D_0802C158;
        D_03000A18->b = D_0802E158;
        D_03000A18->c = D_0802D958;
        D_03000A18->d = D_0801F47A;
        break;
    case 1:
    case 3:
    case 4:
        D_03000A18->a = D_0802B958;
        D_03000A18->b = D_0802C958;
        D_03000A18->c = D_0802D158;
        D_03000A18->d = sub_0801F45C;
        break;
    }
}
