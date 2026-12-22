#include "common.h"

typedef struct Object Object;
struct Object {
    u8 pad0[0x20];
    s32 posX;
    s32 posY;
    u8 pad28[0x68 - 0x28];
    u32 flags68;
    u8 pad6c[4];
    s32 bouncing;
    u8 pad74[0x9C - 0x74];
    Object *onesDigit;
    u8 padA0[0x100 - 0xA0];
    u16 bounceAngle;
    u8 pad102[0x112 - 0x102];
    u16 scale;          /* 0x100 = normal size */
    u8 pad114[0x127 - 0x114];
    u8 isNew;
    u8 unk128;
    u8 pad129[0x133 - 0x129];
    u8 unk133;
    u8 pad134[4];
    u8 flags138;
};
extern s32 sub_08019558(s32, s32);             /* signed division */
extern s32 sub_080195D0(s32, s32);             /* unsigned modulo */
extern Object *sub_08003528(s32);              /* spawn object */
extern void sub_0800431C(Object *, s32, s32);  /* set animation */
extern struct { s32 pad; s32 counter; } *D_030001C8;
extern u8 D_03003E44;                          /* value shown last */
extern s16 D_0801F058[];                       /* sine table */

/* A two-digit on-screen number (counter / 600): this object is the tens digit and
   spawns the ones digit. Both bounce in size when the value changes. */
void sub_0800B5B4(Object *tensDigit) {
    s32 value = sub_08019558(D_030001C8->counter, 600);
    Object *ones;
    if (tensDigit->isNew != 0) {
        tensDigit->posX = 0xDE;
        tensDigit->posY = 0x14;
        tensDigit->unk128 = 0xD;
        tensDigit->unk133 = 1;
        tensDigit->flags68 |= 0x300;
        ones = sub_08003528(0);
        tensDigit->onesDigit = ones;
        ones->posX = 0xE8;
        ones->posY = 0x14;
        ones->unk128 = 0xD;
        tensDigit->onesDigit->flags138 |= 4;
        tensDigit->onesDigit->unk133 = 1;
        tensDigit->onesDigit->flags68 |= 0x300;
        D_03003E44 = value;
    }
    if (D_03003E44 != value) tensDigit->bouncing = 1;
    if (tensDigit->bouncing != 0) {
        tensDigit->scale = 0x100 - D_0801F058[(u8)tensDigit->bounceAngle] / 2;
        tensDigit->bounceAngle += 0xC;
        if (tensDigit->bounceAngle > 0x7F) {
            tensDigit->bouncing = 0;
            tensDigit->bounceAngle = 0;
        }
        tensDigit->onesDigit->scale = tensDigit->scale;
    } else {
        tensDigit->onesDigit->scale = 0x100;
        tensDigit->scale = 0x100;
    }
    sub_0800431C(tensDigit, sub_080195D0(sub_08019558(value, 10), 10) + 0x1D7, 0);
    sub_0800431C(tensDigit->onesDigit, sub_080195D0(value, 10) + 0x1D7, 0);
}
