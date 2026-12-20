#include "common.h"

typedef struct { u8 pad[0x38]; s32 x; s32 y; } X;
typedef struct { u8 pad[0xC]; s32 x; s32 y; } O;
extern u8 *D_03000A18;
extern u16 D_030032B6;
extern u8 D_030032AC;
extern void sub_08004B0C(void *);
extern void sub_08003818(void);
extern void sub_08019368(void);
extern void sub_0800A020(void);
extern double sub_0801A2A8(int);
extern int sub_0801A210(double, double);
#define G (*(X **)&D_03000A18)

void sub_0800CF78(void)
{
    O *obj;
    s32 i;
    s32 j;
    obj = *(O **)((u8 *)G + 0x1B8);
    if (obj != 0) {
        sub_08004B0C(obj);
        G->x = obj->x - 0x68;
        G->y = obj->y - 0x38;
    }
    *((u8 *)G + 0x23) = 1;
    for (j = 0x200; j != 0; j--)
        sub_08003818();
    for (i = 0; sub_0801A210(sub_0801A2A8(i), 30.0) < 0; i++) {
        sub_08019368();
        sub_0800A020();
        D_030032B6 = 0;
        D_030032AC = 1;
    }
    *((u8 *)G + 0x23) = 0;
}
