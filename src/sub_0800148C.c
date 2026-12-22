#include "common.h"

typedef struct { u8 *tiles; u8 pad[0x30]; } Buffer;
typedef struct {
    u16 fadeLevel; u8 p2[0xA]; u32 unkC; u8 p10[3]; u8 brightness; u8 level; u8 p15[2]; u8 bufferIndex; u8 p18[2];
    u8 mode; u8 p1B[0x69];
    Buffer buffers[1]; u8 pad2[0x124 - 0x84 - 0x34]; s32 textDelay; u8 pad3[0x1A8 - 0x128]; s32 script;
} Game;
extern Game *D_03000A18;          /* game state */
extern u32 D_030009DC, D_030009D8; /* VBlank callback, frame counter */
extern u16 D_030009D0;            /* newly pressed keys */
extern u8 D_030032AC;
extern u8 D_030001CC[];           /* OAM buffer */
extern void sub_08000D10(s32);    /* read keys */
extern void sub_08003818(void);
extern void sub_08003B80(void);   /* update objects */
extern void sub_08004258(void);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern s32 sub_0800A718(u8);      /* a level's linked level, or -1 */
extern s32 sub_0800A774(u8);      /* a level's text */
extern void sub_0800A7F8(u8, s32, s32); /* load level */
extern void sub_0800D008(void);
extern void sub_08014980(s32);    /* scroll text */
extern void sub_08014A94(void);
extern u8 sub_08014AFC(s32);      /* run the script, nonzero when done */
extern void sub_08019350(void *, void *, u32); /* CpuFastSet */
extern void sub_08019368(void);
extern void sub_08002E70(void);
#define FRAME_TILES (D_03000A18->buffers[D_03000A18->bufferIndex].tiles)
#define REG_DISPCNT (*(u16 *)0x04000000)
#define BACKDROP_COLOR (*(u16 *)0x05000000)
#define REG_VCOUNT (*(vu16 *)0x04000006)

/* Plays the cutscene linked to the current level, if any: a scripted scene, then a scene with text, then a fade out. */
void sub_0800148C(void)
{
    u8 done = 0;
    s32 sceneLevel;
    s32 text;
    u8 level;
    s32 scriptLevel;
    s32 script;
    u32 savedSceneLevel;
    s32 oamFill, fill, textFill;
    sceneLevel = sub_0800A718(D_03000A18->level);
    text = sub_0800A774(D_03000A18->level);
    if (sceneLevel != -1) {
        sceneLevel <<= 24;
        level = sceneLevel >> 24;
        scriptLevel = sub_0800A718(level);
        script = sub_0800A774(level);
        savedSceneLevel = sceneLevel;
        if (scriptLevel != -1) {
            REG_DISPCNT = 0;
            BACKDROP_COLOR = 0;
            D_030009DC = 0;
            oamFill = 0xA0;
            sub_08019350(&oamFill, D_030001CC, 0x01000100);
            sub_08004A60();
            sub_0800A7F8(scriptLevel, 0, 0);
            sub_08014A94();
            D_030009DC = (u32)sub_08002E70;
            D_03000A18->script = script;
            do {
                sub_08000D10(0);
                fill = 0;
                sub_08019350(&fill, FRAME_TILES, 0x01000200);
                done = sub_08014AFC(0);
                sub_0800D008();
                sub_08003818();
                sub_08003B80();
                sub_08004258();
                sub_0800A020();
                D_030032AC = 1;
                if (D_03000A18->fadeLevel != 0)
                    D_03000A18->fadeLevel--;
                sub_08019368();
            } while (done == 0);
        }
        REG_DISPCNT = 0;
        BACKDROP_COLOR = 0;
        D_030009DC = 0;
        fill = 0xA0;
        sub_08019350(&fill, D_030001CC, 0x01000100);
        sub_08004A60();
        sub_0800A7F8(savedSceneLevel >> 24, 1, 0);
        sub_08014A94();
        D_030009DC = (u32)sub_08002E70;
        D_03000A18->textDelay = 300;
        if (D_03000A18->mode == 3) {
            do {
                sub_08000D10(0);
                textFill = 0;
                sub_08019350(&textFill, FRAME_TILES, 0x01000200);
                if (D_03000A18->textDelay != 0) {
                    D_03000A18->textDelay--;
                    if (D_030009D0 & 0x3FF)
                        D_03000A18->textDelay = 0;
                } else {
                    sub_08014980(text);
                    if (!(D_030009D8 & 7)) {
                        if (D_03000A18->fadeLevel <= 2)
                            D_03000A18->fadeLevel++;
                    }
                }
                sub_0800D008();
                sub_08003818();
                sub_08003B80();
                sub_08004258();
                sub_0800A020();
                D_030032AC = 1;
                sub_08019368();
            } while (D_03000A18->mode == 3);
        }
        while (D_03000A18->brightness <= 0xE) {
            while ((REG_VCOUNT & 0xFF) > 0xA0) ;
            sub_08019368();
            D_03000A18->brightness++;
        }
    }
    D_03000A18->mode = 1;
    D_03000A18->unkC = 0;
}
