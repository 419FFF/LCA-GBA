#include "common.h"

/* Decompiled newlib dtoa helper (__pow5mult): multiplies bigint b by 5^k,
 * using cached powers-of-five bigints and building a new one when needed. */
struct Bigint {
    struct Bigint *next; /* 0x00 */
};

struct Reent {
    u8 pad[0x48];
    struct Bigint *p5s;  /* 0x48: cache of powers of five, linked by next */
};

extern s32 D_0840A778[];      /* p05 = {5, 25, 125} */
extern struct Bigint *sub_0801DF5C(struct Reent *, struct Bigint *, s32, s32); /* __multadd */
extern struct Bigint *sub_0801E154(struct Reent *, s32);                       /* i2b: small int to bigint */
extern struct Bigint *sub_0801E168(struct Reent *, struct Bigint *, struct Bigint *); /* mult */
extern void sub_0801DF44(struct Reent *, struct Bigint *);                     /* __Bfree */

struct Bigint *__pow5mult(struct Reent *reent, struct Bigint *b, s32 exponent)
{
    struct Bigint *p5, *nextP5, *product;
    s32 i;
    if ((i = exponent & 3) != 0)
        b = sub_0801DF5C(reent, b, D_0840A778[i - 1], 0);
    if (!(exponent >>= 2))
        return b;
    if (!(p5 = reent->p5s)) {
        nextP5 = p5;
        p5 = reent->p5s = sub_0801E154(reent, 0x271); /* 625 */
        p5->next = nextP5;
    }
    for (;;) {
        if (exponent & 1) {
            product = sub_0801E168(reent, b, p5);
            sub_0801DF44(reent, b);
            b = product;
        }
        if (!(exponent >>= 1))
            break;
        if (!(nextP5 = p5->next)) {
            nextP5 = sub_0801E168(reent, p5, p5);
            p5->next = nextP5;
            nextP5->next = 0;
        }
        p5 = nextP5;
    }
    return b;
}
