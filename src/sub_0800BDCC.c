#include "common.h"

typedef struct { u8 pad0[0x68]; u32 flags; u8 pad1[0x133-0x6C]; u8 f133; } SA;
typedef struct { u8 pad0[0xC]; u32 flags; u8 pad1[3]; u8 paused; } SB;
typedef struct { u8 pad[0x180]; s32 f180; } SC;
typedef struct {
    s32 x, y;                       /* 24.8 fixed point */
    s32 pad8[2];
    s32 f10;
    s32 targetX, targetY;
    s32 f1c;
    s32 screenX, screenY;
    u8 pad28[0x50-0x28];
    s32 kind;
    u8 pad54[0x70-0x54];
    s32 state;
    u8 pad74[0x100-0x74];
    u16 timer;
    u8 pad102[0x112-0x102];
    u16 scale;                      /* 0x100 is normal size */
    u8 pad114[0x127-0x114];
    u8 isNew;
    u8 f128;
} Obj;
extern SA *D_030032B8;
extern SB *D_03000A18;
extern SC *D_030001C4;
extern u16 D_03006554;
extern s16 D_0801F058[];            /* sine table */
extern void sub_08003474(void *);   /* delete object */
extern f64 sub_0801A2A8(s32);       /* int to double */
extern s32 sub_0801A210(f64, f64);  /* double compare */

/* Object update: eases towards its target, pulses once, then grows and disappears. */
void sub_0800BDCC(Obj *obj) {
    s32 x, y;
    u8 paused;
    s32 step[3];
    s32 newScale;
    if (obj->isNew != 0) {
        obj->f128 = 0xC;
        obj->scale = 0x100;
        D_030032B8->f133 = 1;
        D_030032B8->flags |= 0x300;
    }
    x = obj->x;
    obj->screenX = x >> 8;
    y = obj->y;
    obj->screenY = y >> 8;
    paused = D_03000A18->paused;
    if (paused != 0) return;
    if (obj->state == 2) {
        newScale = obj->scale + 0x20;
        obj->scale = newScale;
        if ((newScale << 16) > 0x02FF0000) {
            if (obj->kind == 2) {
                D_03000A18->flags |= 0x200;
                D_030001C4->f180 = 1;
            }
            sub_08003474(obj);
        }
    } else if (obj->state != 0) {
        obj->scale = 0x100 - (D_0801F058[(u8)obj->timer] / 2);
        obj->timer += 6;
        if (obj->timer > 0x7F) {
            obj->timer = paused;
            obj->state++;
        }
    } else {
        if (obj->timer == 0) {
            step[0] = (obj->targetX - x) / 4;
            step[1] = (obj->targetY - y) / 4;
            obj->x = x + step[0];
            obj->y = y + step[1];
            if (sub_0801A210(sub_0801A2A8(step[0] < 0 ? -step[0] : step[0]), 51.2) < 0)
                obj->state = 1;
        } else {
            obj->timer--;
        }
        obj->scale = 0x100;
    }
    if (D_03006554 == 0 && (D_03000A18->flags & 0x200))
        sub_08003474(obj);
}
