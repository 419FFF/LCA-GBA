#include "common.h"

struct Object {
    u8 pad0[0x20];
    s32 x;
    s32 y;
    u8 pad28[0x40];
    u32 flags;
    u8 pad6C[0x30];
    struct Object *child;
    u8 padA0[0x60];
    u16 pulseAngle;
    u8 pad102[0x10];
    u16 scale;          /* 8.8 */
    u8 pad114[0x13];
    u8 justSpawned;
    u8 unk128;
    u8 pad129[0xA];
    u8 affine;
    u8 pad134[4];
    u8 flags2;
};
struct GameState {
    u8 pad0[8];
    u32 unk8;
    u32 flags;
    u8 pad10[0xA];
    u8 mode;
    u8 pad1B[0xB];
    u8 timerFrameMask;
    u8 pad27[0xD];
    u16 unk34;
    u8 pad36[0xA7];
    u8 unkDD;
    u8 padDE[0x16];
    u16 unkF4;
};
struct LevelState {
    u32 unk0;
    u32 timer;          /* in frames */
};
struct S_B804 {
    u8 pad0[0x190];
    s32 unk190;
};

#define OBJ_FLAG2_SCREEN_SPACE 4
#define GAME_FLAG_PULSE_TIMER 0x100

extern struct LevelState *D_030001C8;
extern struct S_B804 *D_030001C4;
extern struct GameState *D_03000A18;
extern u32 D_030009D8;          /* frame counter */
extern u8 D_03003E44;           /* tens digit of the seconds left */
extern u8 D_03003E45;           /* ones digit of the seconds left */
extern u8 D_03005EDD;
extern u32 D_03003FC0;          /* ones digit on the previous frame */
extern s16 D_0801F058[];        /* sine table, 8.8 */
extern u16 D_080310CC[];        /* timer animation for every two values of the ones digit */
extern struct Object *sub_08003528(s32);    /* creates an object */
extern void sub_0800431C();     /* sets an object's animation */
extern void sub_08004924();     /* sets an object's update callback */
extern void sub_0800B440(void);
extern void sub_0800B4E8(void);
extern void sub_0800B5B4(void);
extern void sub_0800B718(void);
extern u32 sub_08019558(u32, u32);  /* __udivsi3 */
extern u32 sub_080195D0(u32, u32);  /* __umodsi3 */

/* Update callback of the HUD timer: creates its parts, counts the level time down and handles running out. */
void sub_0800B804(struct Object *timerObj)
{
    u32 frames = D_030001C8->timer;
    u32 secs = sub_080195D0(sub_08019558(frames, 60), 60);
    u32 tens = sub_08019558(frames, 600);
    u32 ones;
    u8 animIndex;

    if (timerObj->justSpawned)
    {
        struct Object *obj;

        timerObj->affine = 1;
        timerObj->flags |= 0x300;
        timerObj->x = 0xBA;
        timerObj->y = 0x14;
        timerObj->unk128 = 0xD;
        timerObj->child = sub_08003528(0);
        timerObj->child->x = 0xD2;
        timerObj->child->y = 0x14;
        timerObj->child->flags2 |= OBJ_FLAG2_SCREEN_SPACE;
        timerObj->child->unk128 = 0xD;
        sub_0800431C(timerObj->child, 0x1D6, 0);
        obj = sub_08003528(0);
        sub_08004924(obj, sub_0800B4E8);
        obj->flags2 |= OBJ_FLAG2_SCREEN_SPACE;
        obj = sub_08003528(0);
        sub_08004924(obj, sub_0800B5B4);
        obj->flags2 |= OBJ_FLAG2_SCREEN_SPACE;
    }
    if (D_03000A18->flags & GAME_FLAG_PULSE_TIMER)
    {
        timerObj->scale = 0x100 - D_0801F058[(u8)timerObj->pulseAngle] * 0x60 / 0x100;
        timerObj->pulseAngle += 0xC;
        if (timerObj->pulseAngle > 0x7F)
        {
            timerObj->pulseAngle = 0;
            D_03000A18->flags &= ~GAME_FLAG_PULSE_TIMER;
        }
    }
    else
    {
        timerObj->scale = 0x100;
    }
    if (D_03000A18->unk34 == 0 && (D_03000A18->flags & 0x218) == 0x200
        && D_030001C4->unk190 == 0 && !(D_03000A18->unk8 & 0x10))
    {
        if (D_030001C8->timer != 0)
        {
            if (D_03000A18->mode == 5)
            {
                if (!(D_030009D8 & 1))
                    D_030001C8->timer--;
                if (D_030001C8->timer == 0)
                    sub_0800B718();
            }
            else
            {
                if (!(D_030009D8 & D_03000A18->timerFrameMask))
                    D_030001C8->timer--;
            }
        }
        else
        {
            if (D_03000A18->mode == 5)
            {
                D_03000A18->unkDD = 4;
                D_03000A18->unkF4 = 0x78;
            }
            else
            {
                D_03000A18->mode = 2;
            }
        }
    }
    ones = sub_080195D0(secs, 10);
    animIndex = ones >> 1;
    if (ones == 9 && D_03005EDD == 0 && !(D_03000A18->flags & 0x10)
        && !(D_03000A18->unk8 & 0x10) && ones != D_03003FC0)
    {
        struct Object *obj = sub_08003528(0);

        sub_08004924(obj, sub_0800B440);
        obj->flags2 |= OBJ_FLAG2_SCREEN_SPACE;
        D_03005EDD = 1;
    }
    D_03003FC0 = ones;
    sub_0800431C(timerObj, D_080310CC[animIndex], 0x40);
    D_03003E45 = sub_080195D0(secs, 10);
    D_03003E44 = tens;
}
