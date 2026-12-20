#include "common.h"

typedef struct { s32 a; u16 *b; } Pr;
extern Pr D_03004044[];
extern u16 D_03004074;
extern u8 D_03004005;
extern u16 D_03004016;
extern u16 D_03004018;
void sub_0800431C(s32, u16, s32);
void sub_0801835C(s32, s32, s32);
void sub_08003474(void *);
typedef struct { u8 pad[0x54]; s32 f54; } O;
void sub_08011350(O *o) {
    u16 i;
    if (o->f54 != 0) {
        for (i = 0; i < D_03004074; i++)
            sub_0800431C(D_03004044[i].a, *D_03004044[i].b, 0x19);
        D_03004005 = 1;
        sub_0801835C(0x37, 0x3F, 0);
        D_03004018 = D_03004016;
    }
    sub_08003474(o);
}
