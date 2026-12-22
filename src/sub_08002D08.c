#include "common.h"

typedef struct {
    u8 screenBase[4];   /* per background layer */
    u8 rest[0x30];
} AreaLayout;
typedef struct {
    u8 pad0[0xC]; u32 flags;
    u8 pad10[6]; u8 areaLayout; u8 pad17; u8 altAreaLayout;
    u8 pad19[0xA]; u8 screenBlanked;
    u8 pad24[0x74 - 0x24];
    AreaLayout layouts[1];
} GameState;
extern GameState *D_03000A18;

#define REG_DISPCNT (*(vu16 *)0x04000000)
#define REG_BG0CNT (*(vu16 *)0x04000008)
#define REG_BG1CNT (*(vu16 *)0x0400000A)
#define REG_BG2CNT (*(vu16 *)0x0400000C)
#define REG_BG3CNT (*(vu16 *)0x0400000E)
#define BACKDROP_COLOR (*(vu16 *)0x05000000)

/* Sets the display and background control registers for the current area, or blanks the screen to black. */
void sub_08002D08(void) {
    GameState *game = D_03000A18;
    if (game->screenBlanked != 0) {
        BACKDROP_COLOR = 0;
        REG_DISPCNT = 0x40;
        return;
    }
    if (game->flags & 0x10) {
        REG_DISPCNT = 0x1940;
        REG_BG0CNT = (game->layouts[game->areaLayout].screenBase[0] << 8) | 0x4007;
        REG_BG1CNT = (game->layouts[game->areaLayout].screenBase[1] << 8) | 0x400A;
        REG_BG3CNT = (game->layouts[game->areaLayout].screenBase[3] << 8) | 8;
    } else {
        REG_DISPCNT = 0x1B40;
        REG_BG0CNT = (game->layouts[game->altAreaLayout].screenBase[0] << 8) | 0x4007;
        REG_BG1CNT = (game->layouts[game->altAreaLayout].screenBase[1] << 8) | 0x400E;
        REG_BG2CNT = (game->layouts[game->areaLayout].screenBase[2] << 8) | 5;
        REG_BG3CNT = (game->layouts[game->areaLayout].screenBase[3] << 8) | 4;
    }
}
