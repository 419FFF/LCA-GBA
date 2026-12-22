#include "common.h"

struct BgMapSet { u32 *map[4]; u8 unk10[0x34 - 16]; };
struct Game { u8 unk0[0x16]; u8 frontMapSet; u8 backMapSet; u8 unk18[0x78 - 0x18]; struct BgMapSet mapSets[1]; };
extern struct Game *D_03000A18;   /* game state */
extern u8 D_030001CC[];           /* shadow OAM */
extern u32 D_03003D54, D_03003D58; /* wide tilemaps */
extern u8 D_030032AC;             /* shadow OAM is ready to upload */
extern void sub_08019350(void *, void *, u32); /* CpuFastSet */

/* Zeroes the shadow OAM, both RAM tilemap sets and the two wide tilemaps, and blacks out the backdrop colour. */
void sub_080016E0(void) {
    s32 oamFill = 0xA0, fill1, fill2, fill3, fill4, fill5, fill6, fill7, fill8, fill9, fill10;
    sub_08019350(&oamFill, D_030001CC, 0x01000100);
    fill1 = 0; sub_08019350(&fill1, D_03000A18->mapSets[D_03000A18->backMapSet].map[0], 0x01000200);
    fill2 = 0; sub_08019350(&fill2, D_03000A18->mapSets[D_03000A18->backMapSet].map[1], 0x01000200);
    fill3 = 0; sub_08019350(&fill3, D_03000A18->mapSets[D_03000A18->backMapSet].map[2], 0x01000200);
    fill4 = 0; sub_08019350(&fill4, D_03000A18->mapSets[D_03000A18->backMapSet].map[3], 0x01000200);
    fill5 = 0; sub_08019350(&fill5, D_03000A18->mapSets[D_03000A18->frontMapSet].map[0], 0x01000200);
    fill6 = 0; sub_08019350(&fill6, D_03000A18->mapSets[D_03000A18->frontMapSet].map[1], 0x01000200);
    fill7 = 0; sub_08019350(&fill7, D_03000A18->mapSets[D_03000A18->frontMapSet].map[2], 0x01000200);
    fill8 = 0; sub_08019350(&fill8, D_03000A18->mapSets[D_03000A18->frontMapSet].map[3], 0x01000200);
    fill9 = 0; sub_08019350(&fill9, (void *)D_03003D54, 0x01000400);
    fill10 = 0; sub_08019350(&fill10, (void *)D_03003D58, 0x01000400);
    D_030032AC = 0;
    *(u16 *)0x05000000 = 0;
}
