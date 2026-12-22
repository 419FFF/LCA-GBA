#include "common.h"

typedef struct Object
{
  u8 pad0[0x20];
  s32 posX;
  s32 posY;
  u8 pad28[0x102 - 0x28];
  u16 animFrame;     /* 8.8 fixed point */
  u8 pad104[0x128 - 0x104];
  u8 unk128;
  u8 pad129[3];
  u8 frameCount;
  u8 pad12D[0x138 - 0x12D];
  u8 flags138;
} Object;
extern s32 sub_08000DC8(void);                 /* random byte */
extern u32 sub_080195D0(u8, u8);               /* unsigned modulo */
extern Object *sub_08003528(s32);              /* spawn object */
extern void sub_0800431C(Object *, s32, s32);  /* set animation */
extern void sub_08004924(Object *, void (*)(void)); /* set update callback */
extern void sub_08015350(void);
/* signed division; the divisor is this function's own second argument, left in r1 */
extern u32 sub_08019558(u32);
extern s32 D_0300651C;                         /* rating in icons, 8.8 fixed point */

/* Shows a rating out of five as a centered row of icons: score / total (the total
   is passed through to the division in r1), one full icon per whole point and a
   half icon for a remaining half. */
void sub_08014D10(u32 score)
{
    Object *icons[5];
    u16 count = 0;
    s16 left;
    Object *icon;

    D_0300651C = sub_08019558(score << 8) * 5;
    left = 0x88 - D_0300651C / 16;
    if (D_0300651C < 0x80)
        left -= 16;
    if (D_0300651C > 0x80)
    {
        u16 i;
        for (i = 0; D_0300651C > 0xFF; i++)
        {
            s32 random;
            u8 *frameCount;
            icon = sub_08003528(0);
            icon->posX = count * 32 + left;
            icon->posY = 0x68;
            sub_0800431C(icon, 0x1A4, 0x1E);
            random = sub_08000DC8();
            frameCount = &icon->frameCount;
            icon->animFrame = sub_080195D0(random, *frameCount) << 8;
            sub_08004924(icon, sub_08015350);
            icon->unk128 = 0xC;
            icon->flags138 |= 4;
            D_0300651C -= 0x100;
            icons[count] = icon;
            count++;
        }
        if (D_0300651C > 0x7F)
        {
            icon = sub_08003528(0);
            icon->posX = count * 32 + left;
            icon->posY = 0x68;
            sub_0800431C(icon, 0x230, 0x1E);
            sub_08004924(icon, sub_08015350);
            icon->unk128 = 0xC;
            icon->flags138 |= 4;
            icons[count] = icon;
        }
    }
    else
    {
        icon = sub_08003528(0);
        icon->posX = left;
        icon->posY = 0x68;
        sub_0800431C(icon, 0x230, 0x1E);
        sub_08004924(icon, sub_08015350);
        icon->unk128 = 0xC;
        icon->flags138 |= 4;
        icons[0] = icon;
    }
}
