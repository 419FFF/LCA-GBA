#include "common.h"

typedef struct { u8 *p; u8 pad[0x30]; } Ent;
typedef struct {
    u16 f0; u8 p2[0xA]; u32 fC; u8 p10[3]; u8 f13; u8 f14; u8 p15[2]; u8 f17; u8 p18[2]; u8 f1A; u8 p1B[0x69];
    Ent arr[1]; u8 pad2[0x124 - 0x84 - 0x34]; s32 f124; u8 pad3[0x1A8 - 0x128]; s32 f1A8;
} G;
extern G *D_03000A18;
extern u32 D_030009DC, D_030009D8;
extern u16 D_030009D0;
extern u8 D_030032AC;
extern u8 D_030001CC[];
extern void sub_08000D10(s32);
extern void sub_08003818(void);
extern void sub_08003B80(void);
extern void sub_08004258(void);
extern void sub_08004A60(void);
extern void sub_0800A020(void);
extern s32 sub_0800A718(u8);
extern s32 sub_0800A774(u8);
extern void sub_0800A7F8(u8, s32, s32);
extern void sub_0800D008(void);
extern void sub_08014980(s32);
extern void sub_08014A94(void);
extern u8 sub_08014AFC(s32);
extern void sub_08019350(void *, void *, u32);
extern void sub_08019368(void);
extern void sub_08002E70(void);
#define SRC (D_03000A18->arr[D_03000A18->f17].p)

void sub_0800148C(void)
{
    u8 r6 = 0;
    s32 r5;
    s32 spC;
    u8 r4;
    s32 r7;
    s32 r10;
    u32 sp10;
    s32 sp0, sp4, sp8;
    r5 = sub_0800A718(D_03000A18->f14);
    spC = sub_0800A774(D_03000A18->f14);
    if (r5 != -1) {
        r5 <<= 24;
        r4 = r5 >> 24;
        r7 = sub_0800A718(r4);
        r10 = sub_0800A774(r4);
        sp10 = r5;
        if (r7 != -1) {
            *(u16 *)0x04000000 = 0;
            *(u16 *)0x05000000 = 0;
            D_030009DC = 0;
            sp0 = 0xA0;
            sub_08019350(&sp0, D_030001CC, 0x01000100);
            sub_08004A60();
            sub_0800A7F8(r7, 0, 0);
            sub_08014A94();
            D_030009DC = (u32)sub_08002E70;
            D_03000A18->f1A8 = r10;
            do {
                sub_08000D10(0);
                sp4 = 0;
                sub_08019350(&sp4, SRC, 0x01000200);
                r6 = sub_08014AFC(0);
                sub_0800D008();
                sub_08003818();
                sub_08003B80();
                sub_08004258();
                sub_0800A020();
                D_030032AC = 1;
                if (D_03000A18->f0 != 0)
                    D_03000A18->f0--;
                sub_08019368();
            } while (r6 == 0);
        }
        *(u16 *)0x04000000 = 0;
        *(u16 *)0x05000000 = 0;
        D_030009DC = 0;
        sp4 = 0xA0;
        sub_08019350(&sp4, D_030001CC, 0x01000100);
        sub_08004A60();
        sub_0800A7F8(sp10 >> 24, 1, 0);
        sub_08014A94();
        D_030009DC = (u32)sub_08002E70;
        D_03000A18->f124 = 0x12C;
        if (D_03000A18->f1A == 3) {
            do {
                sub_08000D10(0);
                sp8 = 0;
                sub_08019350(&sp8, SRC, 0x01000200);
                if (D_03000A18->f124 != 0) {
                    D_03000A18->f124--;
                    if (D_030009D0 & 0x3FF)
                        D_03000A18->f124 = 0;
                } else {
                    sub_08014980(spC);
                    if (!(D_030009D8 & 7)) {
                        if (D_03000A18->f0 <= 2)
                            D_03000A18->f0++;
                    }
                }
                sub_0800D008();
                sub_08003818();
                sub_08003B80();
                sub_08004258();
                sub_0800A020();
                D_030032AC = 1;
                sub_08019368();
            } while (D_03000A18->f1A == 3);
        }
        while (D_03000A18->f13 <= 0xE) {
            while ((*(vu16 *)0x04000006 & 0xFF) > 0xA0) ;
            sub_08019368();
            D_03000A18->f13++;
        }
    }
    D_03000A18->f1A = 1;
    D_03000A18->fC = 0;
}
