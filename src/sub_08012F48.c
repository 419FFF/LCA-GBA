#include "common.h"

typedef struct { u8 pad[0x20]; s32 x; s32 y; u8 pad2[0x138-0x28]; u8 flags; } Obj;
extern u8 D_03005F95;               /* set once the title level has been loaded */
extern void *D_030009DC;            /* a callback */
extern u8 *D_03000A18;
extern u8 D_030041BC;
extern u8 D_08033C98[];             /* "TITLE" */
Obj *sub_08003528(s32);             /* new object */
int sub_0800431C(void *obj, s32 animation, s32);
int sub_08004924(void *obj, void *update);
int sub_0800A7F8(u8 level, u8, s32); /* load level */
u8 sub_0800AC94(void *name);        /* level number from its name */
extern void sub_08002E70(void);
extern void sub_08012DBC(void);
extern void sub_08012EE4(void);

/* Sets up the title screen: loads its level on the first visit and creates its animated objects. */
void sub_08012F48(void) {
    Obj *obj;
    u8 loaded = D_03005F95;
    if (loaded == 0) {
        D_030009DC = 0;
        sub_0800A7F8(sub_0800AC94(D_08033C98), *(u8 *)(D_03000A18 + 0x20), 0);
        D_030009DC = sub_08002E70;
        *(u8 *)(D_03000A18 + 0x20) = loaded;
        D_03005F95 = 1;
    }
    D_030041BC = 4;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012DBC);
    obj->flags |= 4;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x20D, 0);
    obj->flags |= 4;
    obj->x = 0x6C; obj->y = 0x64;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x25E, 0);
    obj->flags |= 4;
    obj->x = 0x8F; obj->y = 0x61;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x20E, 0);
    obj->flags |= 4;
    obj->x = 0x8A; obj->y = 0x7B;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x25E, 0);
    obj->flags |= 4;
    obj->x = 0xAF; obj->y = 0x78;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x20F, 0);
    obj->flags |= 4;
    obj->x = 0xA9; obj->y = 0x93;
    obj = sub_08003528(0);
    sub_08004924(obj, sub_08012EE4);
    sub_0800431C(obj, 0x210, 0);
    obj->flags |= 4;
    obj->x = 0xCD; obj->y = 0x93;
}
