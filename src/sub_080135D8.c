#include "common.h"

typedef struct { u8 p0[32]; s32 x; s32 y; u8 p28[256-40]; s16 index; u8 p102[292-258]; u8 x124; u8 p125[296-293]; u8 x128; u8 p129[312-297]; u8 flags; } Object;
extern u8 D_03005F95;           /* music needs starting */
extern u8 D_03005F96;           /* extra sprites need spawning */
extern u32 D_030009DC;          /* VBlank callback */
extern Object *D_030041B4[];
extern u8 D_08033CC4[];         /* "MENU" */
extern Object *sub_08003528(s32);                   /* spawn object */
extern void sub_0800431C(Object *, s32, s32);       /* set animation */
extern void sub_08004924(Object *, void *);         /* set update callback */
extern void sub_0800A7F8(u8, s32, s32);
extern u8 sub_0800AC94(void *);
extern void sub_08002E70(void);
extern void sub_08012E6C(void);

/* Spawns the menu's four items in a row and, when requested, two more sprites. */
void sub_080135D8(void) {
    Object *obj;
    u8 i;
    if (D_03005F95 == 1) {
        D_030009DC = 0;
        sub_0800A7F8(sub_0800AC94(D_08033CC4), 0, 0);
        D_030009DC = (u32)sub_08002E70;
        D_03005F95 = 0;
    }
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012E6C);
    sub_0800431C(obj, 0x20D, 0);
    obj->flags |= 4;
    obj->x = 0x30; obj->y = 0x32;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012E6C);
    sub_0800431C(obj, 0x20E, 0);
    obj->flags |= 4;
    obj->x = 0x74; obj->y = 0x32;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012E6C);
    sub_0800431C(obj, 0x20F, 0);
    obj->flags |= 4;
    obj->x = 0xB8; obj->y = 0x32;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012E6C);
    sub_0800431C(obj, 0x210, 0);
    obj->flags |= 4;
    obj->x = 0xDC; obj->y = 0x32;
    if (D_03005F96 != 0) {
        for (i = 0; i < 2; i++) {
            obj = sub_08003528(0);
            obj->flags = 4;
            obj->x128 = 0xC;
            obj->index = i;
            D_030041B4[i] = obj;
            sub_0800431C(obj, 0x259, 0);
        }
        D_03005F96 = 0;
    }
}
