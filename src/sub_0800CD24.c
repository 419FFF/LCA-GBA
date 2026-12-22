#include "common.h"

typedef struct {
    u8 p0[0x20]; s32 x; s32 y; u8 p28[0x64 - 0x28]; u32 flags; u32 unk68; u32 scalePhase; u32 bobPhase;
    u8 p74[0x102 - 0x74]; u16 unk102; u8 p104[0x112 - 0x104]; u16 unk112; u16 flashTimer; u8 p116[0x127 - 0x116];
    u8 unk127; u8 palette; u8 p129[6]; u8 unk12F; u8 unk130; u8 p131[2]; u8 unk133;
} Object;
typedef struct { u16 fadeLevel; u8 p2[0x1D]; u8 unk1F; u8 p20[0x14]; u16 timer; } Game;
#define OBJ_RELEASE_REQUEST 0x200
extern Object *D_03000A1C[];      /* players */
extern Game *D_03000A18;          /* game state */
extern u16 D_03003FF4;            /* frames held */
extern u8 D_03005EE0;             /* release allowed */
extern s16 D_0801F058[];          /* sine table */
extern void sub_08002EEC(s32);    /* restart the level music */
extern void sub_08003474(Object *); /* remove object */
extern void sub_0800431C(Object *, s32, s32); /* set animation */
extern void sub_0800492C(Object *, void (*)(void)); /* set update callback */
extern void sub_0800CBF8(Object *);
extern void sub_0800D2B0(Object *);
extern void sub_08005DF4(void);   /* blink for a while */

/* Update of an object that floats mid-screen, pulsing and bobbing, until the player is released from it or it times out. */
void sub_0800CD24(Object *o)
{
    s32 j = 0;
    s32 i = 0;
    s32 sine;

    D_03000A1C[i]->palette = 0;
    if (D_03003FF4 >= 240.0)
        D_03005EE0 = 1;
    else
        D_03003FF4++;

    if ((D_03000A1C[0]->flags & OBJ_RELEASE_REQUEST) && j == 0) {
        if (D_03005EE0 != 0) {
            Game *g;
            D_03000A1C[i]->unk130 = 0;
            D_03000A1C[i]->unk102 = 0;
            D_03000A1C[i]->unk12F = 1;
            D_03000A1C[i]->flags &= ~OBJ_RELEASE_REQUEST;
            sub_0800D2B0(D_03000A1C[i]);
            D_03000A1C[i]->unk112 = D_03000A1C[i]->palette;
            D_03000A1C[i]->flashTimer = 120;
            sub_0800492C(D_03000A1C[i], sub_08005DF4);
            sub_08003474(o);
            sub_08002EEC(1);
            g = D_03000A18;
            g->unk1F = D_03005EE0 = 0;
            g->timer = 0;
        }
        return;
    }
    if (o->unk127 != 0 && !(D_03000A1C[0]->flags & OBJ_RELEASE_REQUEST)) {
        o->palette = 0xC;
        o->x = 120;
        o->y = 80;
        sub_0800431C(o, 0x267, 0);
        o->unk133 = 1;
        o->unk68 |= 0x300;
    }
    sine = D_0801F058[o->scalePhase & 0xFF];
    o->unk112 = 0x100 - (sine >> 1);
    o->scalePhase = (o->scalePhase + 1) & 0xFF;
    o->y = ((D_0801F058[o->bobPhase & 0xFF] * 5) >> 6) + 80;
    o->bobPhase = (o->bobPhase + 4) & 0xFF;
    if (D_03000A1C[i]->flags & OBJ_RELEASE_REQUEST)
        D_03000A1C[i]->flags &= ~OBJ_RELEASE_REQUEST;
    if (D_03005EE0 != 0 && D_03000A18->timer > 0x77) {
        if (D_03000A18->fadeLevel <= 0xF)
            D_03000A18->fadeLevel++;
        if (D_03000A18->fadeLevel == 0x10) {
            sub_08003474(o);
            sub_0800CBF8(D_03000A1C[i]);
            D_03000A18->timer = 0;
            D_03000A1C[i]->unk112 = D_03000A1C[i]->palette;
            D_03000A1C[i]->flashTimer = 120;
            sub_0800492C(D_03000A1C[i], sub_08005DF4);
            D_03003FF4 = 0;
            D_03005EE0 = 0;
        }
    } else {
        D_03000A18->timer++;
    }
}
