#include "common.h"

typedef struct { s32 x; s32 y; u8 pad8[0xC]; s32 x2; s32 y2; u8 pad1C[4]; s32 x3; s32 y3; u8 pad28[0x48]; s32 symbol; u8 pad74[0x8C]; s16 column; u8 pad102[0x26]; u8 frameNo; u8 pad129[0xF]; u8 unk138; } SymbolDial;
typedef struct { u8 pad0[0x14]; u8 level; u8 pad15[0x141]; u8 code[8]; } Game;
extern Game *D_03000A18;       /* game state */
extern u8 D_03005F93;          /* selected dial */
extern u8 D_03005F92;          /* dial input locked */
extern u16 D_030009D0;         /* newly pressed keys */
extern SymbolDial *sub_08003528(s32);                  /* create object */
extern void sub_0800431C(SymbolDial *, s32, s32);      /* set animation */
extern void sub_08004924(SymbolDial *, void *);        /* set update callback */
extern void sub_0800AC60(u8, void *);                  /* load the level's code */
extern void sub_080130D4(void);                        /* dial update */

/* Creates the five symbol dials of the code-entry screen, each starting on a digit of the level's code. */
void sub_08013A14(void) {
    u16 i = 0;
    s32 y;
    D_03005F93 = 0;
    sub_0800AC60(D_03000A18->level, D_03000A18->code);
    y = 0x60;
    do {
        s32 x = (s32)((i * 0x280000) + 0x280000) >> 16;
        SymbolDial *dial = sub_08003528(0);
        s32 symbol;
        dial->x2 = x;
        dial->x = x;
        dial->x3 = x;
        dial->y2 = y;
        dial->y = y;
        dial->y3 = y;
        sub_0800431C(dial, 0xF0, 0x1E);
        sub_08004924(dial, sub_080130D4);
        dial->frameNo = 0;
        dial->unk138 = 4;
        dial->column = (s8)D_03005F93++;
        symbol = D_03000A18->code[i] - '0';
        dial->symbol = symbol;
        if (symbol <= 4) { if (symbol < 0) symbol = 0; } else symbol = 4;
        dial->symbol = symbol;
        i++;
    } while (i <= 4);
    D_03005F93 = 0;
    D_03005F92 = 0;
    D_030009D0 &= 0xFC00;
}
