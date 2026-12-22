#include "common.h"

typedef struct { s32 x, y; } Position;

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    u8 pad10[6];
    u8 areaLayout;
    u8 backAreaLayout;
    u8 altAreaLayout;
    u8 backAltAreaLayout;
    u8 pad1A[0x22 - 0x1A];
    u8 unk22;
    u8 pad23[0x38 - 0x23];
    Position camera;
    u8 pad40[0x15E - 0x40];
    u8 framesSinceRedraw;
} GameState;

extern GameState *D_03000A18;
extern u8 D_030032AC;
extern void sub_080010F8(void);
extern void sub_08002D08(void);
extern void sub_0800A1BC(void);

#define LAYOUT_SIZE 0x34

/* Per-frame background update: flips the double-buffered layouts, periodically redraws the map and repositions its layout under the camera, then writes the scroll and control registers. */
void sub_080011F4(void) {
    s32 offset, firstOffset;
    s32 *x;
    s32 *y;
    s32 *tileX;
    s32 *clampedY;
    s32 *tileY;
    s32 *clampedX;
    u8 oldAreaLayout;
    u8 oldAltAreaLayout;
    u8 unk22;
    u8 *clampYBase;
    GameState *game;
    GameState *swapped;
    GameState *current;
    u8 *xPosition;
    u8 *yBase;
    u8 *xBase;
    u8 *redrawn;

    game = D_03000A18;
    oldAreaLayout = game->areaLayout;
    if (D_030032AC != 0) {
        game->areaLayout = game->backAreaLayout;
        D_03000A18->backAreaLayout = oldAreaLayout;
        current = D_03000A18;
        if (!(current->flags & 0x10)) {
            unk22 = current->unk22;
            if (unk22 == 0) {
                if (current->framesSinceRedraw > 3) {
                    oldAltAreaLayout = current->altAreaLayout;
                    sub_080010F8();
                    swapped = D_03000A18;
                    swapped->altAreaLayout = swapped->backAltAreaLayout;
                    D_03000A18->backAltAreaLayout = oldAltAreaLayout;
                    D_03000A18->framesSinceRedraw = unk22;
                    redrawn = (u8 *)D_03000A18;
                    firstOffset = ((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE;
                    xBase = redrawn + 0x88;
                    xPosition = xBase + firstOffset;
                    *(Position *)xPosition = ((GameState *)redrawn)->camera;
                    x = (s32 *)(xBase + (((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE));
                    *x -= 0x18;
                    offset = ((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE;
                    yBase = redrawn + 0x8C;
                    y = (s32 *)(yBase + offset);
                    *y -= 0x14;
                    tileX = (s32 *)(xBase + (((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE));
                    *tileX = *tileX >> 4;
                    tileY = (s32 *)(yBase + (((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE));
                    *tileY = *tileY >> 4;
                    clampedX = (s32 *)(xBase + (((GameState *)redrawn)->backAltAreaLayout * LAYOUT_SIZE));
                    if (*clampedX < 0) {
                        *clampedX = 0;
                    }
                    clampYBase = (u8 *)D_03000A18;
                    offset = ((GameState *)clampYBase)->backAltAreaLayout * LAYOUT_SIZE;
                    clampYBase += 0x8C;
                    clampedY = (s32 *)(clampYBase + offset);
                    if (*clampedY < 0) {
                        *clampedY = 0;
                    }
                }
                sub_0800A1BC();
            }
        }
        sub_08002D08();
    }
}
