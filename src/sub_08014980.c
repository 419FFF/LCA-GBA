#include "common.h"

typedef struct { s32 tilemap; u8 pad[0x30]; } Layer;
typedef struct {
    u8 pad0[0x17];
    u8 textLayer;
    u8 pad18[2];
    u8 state;
    u8 pad1B[0x36 - 0x1B];
    u16 scrollTicks;
    u8 pad38[0x84 - 0x38];
    Layer layers[1];
} Screen;
extern s32 D_03003D40;
extern Screen *D_03000A18;
extern u8 D_03006514;
extern u16 D_03006516;
extern u8 D_030005CC[];
extern s32 D_030042D8;
extern s32 D_030009D8;
extern u16 D_030009D0;
extern void sub_0801AE94(s32, s32, s32);
extern void sub_0801AF24(void *, s32);
extern u16 sub_080006FC(void *, s32, s32, s32, s32);
extern void sub_0801AE34(s32, s32, s32);

// Scrolls a block of text up the screen row by row; a key press or the last line scrolling past ends it.
void sub_08014980(s32 textId) {
    s32 row = 0;
    s32 textBuf = D_03003D40;
    s32 tilemap = D_03000A18->layers[D_03000A18->textLayer].tilemap;
    s32 dest, src, line;
    if (D_03006514 != 0) {
        sub_0801AE94(textBuf, 0, 0x2800);
        sub_0801AF24(D_030005CC, textId);
        D_03006516 = sub_080006FC(D_030005CC, -1, 0, 0xE, textBuf);
        D_030042D8 = 0x15;
        D_03006514 = 0;
    }
    if (!(D_030009D8 & 3)) {
        Screen *screen = D_03000A18;
        screen->scrollTicks++;
        if (!(screen->scrollTicks & 7)) {
            D_030042D8--;
            screen->scrollTicks = 0;
        }
    }
    line = D_030042D8;
    if (line <= 0x14) {
        dest = (line << 6) + tilemap;
        src = (row << 6) + textBuf;
        do {
            if (line >= 0) {
                sub_0801AE34(dest, src, 0x40);
            }
            src += 0x40;
            row++;
            dest += 0x80;
            line += 2;
        } while (line <= 0x14);
    }
    if (row > D_03006516 + 0xC) {
        D_03000A18->state = 1;
    }
    if (D_030009D0 & 0x3FF) {
        D_03000A18->state = 1;
    }
}
