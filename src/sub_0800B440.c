#include "common.h"

/* Positions and velocities are 8.8 fixed point. */
typedef struct {
    u8 unk0[0x14];
    s32 fixedX, fixedY; s32 unk1C; s32 x, y; s32 unk28; s32 velX, velY;
    u8 unk34[0xCC]; u16 timer; u8 unk102[0x25]; u8 isNew; u8 state;
} PopOffObject;
extern void sub_0800431C(PopOffObject *, u32, u32); /* set animation */
extern void sub_08003474(PopOffObject *);           /* remove object */
extern f64 sub_0801A2A8(s32);                       /* int to double */
extern f64 sub_08019B1C(f64, f64);                  /* double add (mislabelled __muldf3) */
extern s32 sub_0801A324(f64);                       /* double to int */
extern u8 D_03005EDD;

/* Launches the object up and to the right on its first update, lets it fall, and removes it after 0x78 frames. */
void sub_0800B440(PopOffObject *obj) {
    if (obj->isNew != 0) {
        obj->x = 0xBA;
        obj->y = 0x14;
        obj->fixedX = obj->x << 8;
        obj->fixedY = obj->y << 8;
        obj->state = 0x0D;
        obj->velX = 0x200;
        obj->velY -= 0x200;
        sub_0800431C(obj, 0x1CB, 0x40);
    }
    obj->fixedX += obj->velX;
    obj->fixedY += obj->velY;
    obj->x = obj->fixedX >> 8;
    obj->y = obj->fixedY >> 8;
    obj->velY = sub_0801A324(sub_08019B1C(sub_0801A2A8(obj->velY), 51.2)); /* gravity */
    if (obj->timer++ > 0x77) {
        sub_08003474(obj);
        D_03005EDD = 0;
    }
}
