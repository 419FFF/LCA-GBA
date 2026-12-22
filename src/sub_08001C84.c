#include "common.h"

typedef struct
{
  s32 tilemap;
  s32 tileX;
  s32 tileY;
  s32 unkC;
  s32 unk10;
  u8 pad14[0x34 - 0x14];
} BgLayer;
typedef struct
{
  u16 fadeLevel;
  u8 pad2[0x13 - 2];
  u8 transitionTimer;
  u8 pad14[3];
  u8 clearLayer;
  u8 scrollLayer;
  u8 pad19;
  u8 mode;
  u8 unk1B;
  u8 pad1C[4];
  u8 unk20;
  u8 pad21[0x38 - 0x21];
  s32 cameraX;
  s32 cameraY;
  u8 pad40[0x84 - 0x40];
  BgLayer layers[1];
} GameState;
extern GameState *D_03000A18;          /* game state */
extern void (*D_030009DC)(void);       /* VBlank callback */
extern u8 D_030001CC[];                /* OAM buffer */
extern s32 D_0300410C;                 /* current menu */
extern u8 D_03005F94;                  /* the menu was just opened */
extern u8 D_03004110;                  /* selected menu item */
extern u8 D_030032AC;                  /* OAM copy pending */
extern u8 D_080311B8[];                /* text palette */
extern vu16 D_04000006;                /* REG_VCOUNT */
extern void sub_08000D10(s32);         /* read keys */
extern void sub_08000DFC(s32, void *); /* load text tiles and palette */
extern void sub_08002E70(void);        /* VBlank handler */
extern void sub_08003818(void);        /* activate objects near the camera */
extern void sub_08003B80(void);        /* update active objects */
extern void sub_08004258(void);        /* build OAM buffer */
extern void sub_08004A60(void);        /* reset objects */
extern void sub_0800A020(void);        /* update camera and tilemaps */
extern void sub_0800C16C(void);        /* create the screen's objects */
extern void sub_0801345C(void);        /* run the current menu */
extern void sub_08019350(void *, void *, u32); /* CpuFastSet */
extern void sub_08019368(void);        /* VBlankIntrWait */

/* Sets up a menu screen, runs its frame loop until the game mode leaves 0, then counts the transition timer up to 15. */
void sub_08001C84(void)
{
  GameState *unused;
  s32 oamFill;
  s32 tilemapFill;
  GameState *state;
  *((vu16 *) 0x04000000) = 0;
  *((vu16 *) 0x05000000) = 0;
  D_030009DC = 0;
  oamFill = 0xA0;
  sub_08019350(&oamFill, D_030001CC, 0x01000100);
  sub_08004A60();
  D_0300410C = 0;
  D_03005F94 = 1;
  D_03004110 = 0;
  sub_0800C16C();
  sub_08000DFC(*((s32 *) (((u8 *) D_03000A18) + 0x16C)), D_080311B8);
  D_03000A18->unk1B = 0;
  unused = D_03000A18;
  state = D_03000A18;
  D_03000A18->cameraY = 0;
  D_03000A18->cameraX = 0;
  D_03000A18->layers[D_03000A18->scrollLayer].tileX = (D_03000A18->layers[D_03000A18->scrollLayer].tileY = 0);
  D_03000A18->layers[D_03000A18->scrollLayer].unkC = (D_03000A18->layers[D_03000A18->scrollLayer].unk10 = 0);
  D_030009DC = sub_08002E70;
  D_03000A18->unk20 = 1;
  if (D_03000A18->mode == 0)
  {
    do
    {
      sub_08019368();
      sub_08000D10(0);
      tilemapFill = 0;
      sub_08019350(&tilemapFill, (void *) D_03000A18->layers[D_03000A18->clearLayer].tilemap, 0x01000200);
      sub_0801345C();
      sub_08003818();
      sub_08003B80();
      sub_08004258();
      sub_0800A020();
      if (D_03000A18->fadeLevel != 0)
      {
        D_03000A18->fadeLevel--;
      }
      if (D_03000A18->transitionTimer != 0)
      {
        D_03000A18->transitionTimer--;
      }
      D_030032AC = 1;
    }
    while (D_03000A18->mode == 0);
  }
  while (D_03000A18->transitionTimer <= 0xE)
  {
    while ((D_04000006 & 0xFF) > 0xA0)
    {
    }

    sub_08019368();
    D_03000A18->transitionTimer++;
  }

}
