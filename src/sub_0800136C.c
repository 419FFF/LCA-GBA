#include "common.h"

typedef struct { s32 v; u8 pad[0x30]; } Ent;
typedef struct {
    u16 unk0;
    u8 pad2[0x11];
    u8 unk13;
    u8 pad14[3];
    u8 unk17;
    u8 pad18[2];
    u8 unk1A;
    u8 pad1B[0x84 - 0x1B];
    Ent e[1];
} G;
extern G *D_03000A18;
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

#define VC (*(vu16 *)0x04000006)

void sub_0800136C(void) {
    s32 sp0, sp4;
    *(vu16 *)0x04000000 = 0;
    *(vu16 *)0x05000000 = 0;
    D_030009DC = 0;
    sp0 = 0xA0;
    sub_08019350(&sp0, D_030001CC, 0x01000100);
    sub_08004A60();
    sub_08014B1C();
    sub_0800A7F8(sub_0800AC94(D_0801F514), 1, 1);
    D_030009DC = sub_08002E70;
    if (D_03000A18->unk1A == 4) {
        do {
            sub_08000D10(0);
            if (D_03000A18->unk13 != 0) {
                D_03000A18->unk13--;
            }
            sp4 = 0;
            sub_08019350(&sp4, (void *)D_03000A18->e[D_03000A18->unk17].v, 0x01000200);
            sub_0800AB98(8);
            sub_0801505C();
            sub_08003818();
            sub_08003B80();
            sub_08004258();
            sub_0800A020();
            if (D_03000A18->unk0 != 0) {
                D_03000A18->unk0--;
            }
            D_030032AC = 1;
            sub_08019368();
        } while (D_03000A18->unk1A == 4);
    }
    sub_0800AB98(1);
    while (D_03000A18->unk13 <= 0xE) {
        while ((VC & 0xFF) > 0xA0) ;
        sub_08019368();
        D_03000A18->unk13++;
    }
}
