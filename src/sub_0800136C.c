#include "common.h"

typedef struct { s32 tilemap; u8 pad[0x30]; } Layer;
typedef struct {
    u16 brightness;
    u8 pad2[0x11];
    u8 fade;
    u8 pad14[3];
    u8 clearLayer;
    u8 pad18[2];
    u8 state;
    u8 pad1B[0x84 - 0x1B];
    Layer layers[1];
} Screen;
extern Screen *D_03000A18;
extern void (*D_030009DC)(void);
extern u8 D_030032AC;
extern u8 D_030001CC[];
extern u8 D_0801F514[];
extern void sub_08000D10(s32);
extern void sub_08002E70(void);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern void sub_0800A7F8(u8, s32, s32);
extern void sub_0800AB98(s32);
extern u8 sub_0800AC94(void *);
extern void sub_08014B1C(void);
extern void sub_0801505C(void);
extern void sub_08019350(s32 *, void *, s32);
extern void sub_08019368(void);

#define VCOUNT (*(vu16 *)0x04000006)

// Sets up a screen, runs its frame loop while the state is 4, then steps the fade up to full.
void sub_0800136C(void) {
    s32 oamFill, tileFill;
    *(vu16 *)0x04000000 = 0;
    *(vu16 *)0x05000000 = 0;
    D_030009DC = 0;
    oamFill = 0xA0;
    sub_08019350(&oamFill, D_030001CC, 0x01000100);
    sub_08004A60();
    sub_08014B1C();
    sub_0800A7F8(sub_0800AC94(D_0801F514), 1, 1);
    D_030009DC = sub_08002E70;
    if (D_03000A18->state == 4) {
        do {
            sub_08000D10(0);
            if (D_03000A18->fade != 0) {
                D_03000A18->fade--;
            }
            tileFill = 0;
            sub_08019350(&tileFill, (void *)D_03000A18->layers[D_03000A18->clearLayer].tilemap, 0x01000200);
            sub_0800AB98(8);
            sub_0801505C();
            sub_08003818();
            sub_08003B80();
            sub_08004258();
            sub_0800A020();
            if (D_03000A18->brightness != 0) {
                D_03000A18->brightness--;
            }
            D_030032AC = 1;
            sub_08019368();
        } while (D_03000A18->state == 4);
    }
    sub_0800AB98(1);
    while (D_03000A18->fade <= 0xE) {
        while ((VCOUNT & 0xFF) > 0xA0) ;
        sub_08019368();
        D_03000A18->fade++;
    }
}
