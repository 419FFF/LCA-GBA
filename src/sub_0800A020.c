#include "common.h"

/* Room origin, in 16-pixel units. */
struct Room { s32 x; s32 y; u8 rest[0x2C]; };
struct GameState {
    u8 pad0[0x19]; u8 room; u8 mode; u8 unk1B; u8 pad1[0x1C]; s32 cameraX; s32 cameraY; u8 pad2[0x48];
    struct Room rooms[4]; u8 pad3[6]; u8 redrawBand;
};
/* Level size is in 8-pixel tiles. */
struct LevelMap { u8 pad[0x10]; s32 width; s32 height; };
extern struct GameState *D_03000A18; /* game state */
extern struct LevelMap *D_03003D3C;  /* current level map */
extern u16 *D_03003D54;              /* tilemap buffer, layer 0 */
extern u16 *D_03003D58;              /* tilemap buffer, layer 1 */
extern u32 D_03003DE8[];             /* map data of each layer */
extern u32 D_03003D44;               /* tile remap table, layer 0 */
extern u32 D_03003D48;               /* tile remap table, layer 1 */
extern void sub_08009F10(void);      /* step tile animations */
extern void sub_08011710(void *, u32, s32, s32, s32, u32, u8); /* draw one band of a map layer */
extern void sub_08019350(const void *, void *, u32); /* CpuFastSet */
#define DmaFill(tmp, dest) { tmp = 0; { vu32 *dma = (vu32 *)0x040000D4; dma[0] = (u32)&tmp; dma[1] = (u32)(dest); dma[2] = 0x85000100; dma[2]; } }
static inline void CpuFill2(vu32 *tmp, void *dest) { *tmp = 0; sub_08019350((void *)tmp, dest, 0x01000100); }
static inline void CpuSet2(vu32 *tmp, void *dest) { sub_08019350((void *)tmp, dest, 0x01000100); }

/* Keeps the camera inside the level, animates tiles, and redraws one of the four
   8-row bands of both background tilemaps per call. */
void sub_0800A020(void)
{
    if (D_03000A18->cameraX < 0)
        D_03000A18->cameraX = 0;
    if (D_03000A18->cameraY < 0)
        D_03000A18->cameraY = 0;
    if (D_03000A18->cameraX > (D_03003D3C->width - 0x20) * 8)
        D_03000A18->cameraX = (D_03003D3C->width - 0x20) * 8;
    if (D_03000A18->cameraY > (D_03003D3C->height - 0x14) * 8)
        D_03000A18->cameraY = (D_03003D3C->height - 0x14) * 8;
    if (D_03000A18->unk1B == 0 && D_03000A18->redrawBand == 0 && D_03000A18->mode != 3)
        sub_08009F10();
    if (D_03000A18->redrawBand <= 3) {
        u16 offset = D_03000A18->redrawBand << 9;
        u16 *dest0 = D_03003D54 + offset;
        u16 *dest1 = D_03003D58 + offset;
        vu32 fill0;
        vu32 fill1;
        if (D_03000A18->mode == 5) {
            CpuFill2(&fill0, dest0);
            fill1 = 0;
            CpuSet2(&fill1, dest1);
        } else {
            DmaFill(fill1, dest0);
            DmaFill(fill1, dest1);
        }
        sub_08011710(D_03003D54, D_03003DE8[0], D_03000A18->rooms[D_03000A18->room].x * 2, D_03000A18->rooms[D_03000A18->room].y * 2, 0x40, D_03003D44, D_03000A18->redrawBand);
        sub_08011710(D_03003D58, D_03003DE8[1], D_03000A18->rooms[D_03000A18->room].x * 2, D_03000A18->rooms[D_03000A18->room].y * 2, 0x40, D_03003D48, D_03000A18->redrawBand);
        D_03000A18->redrawBand++;
    }
}
