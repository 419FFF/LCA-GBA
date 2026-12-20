#include "common.h"

typedef struct { u8 pad[4]; s32 unk4; } A;
typedef struct { u8 pad[0xC]; u32 unkC; } B;
extern u8 D_030005CC[];
extern u8 D_08031578[], D_08031580[], D_08031584[];
extern u16 D_03004018, D_03004016;
extern u32 D_030009D8;
extern A *D_030001C8;
extern B *D_03000A18;
extern u32 sub_08000D58(s32);
extern void sub_0801AF24();
extern void sub_080006FC(void *, s32, s32, s32, s32);
extern s32 sub_080193AC(s32, s32);
extern void sub_0801835C(s32, s32, s32);

void sub_08010D10(void) {
    sub_0801AF24(D_030005CC, D_08031578, sub_08000D58(0), D_03004018);
    sub_080006FC(D_030005CC, -1, 11, 14, 0);
    if (!(D_030009D8 & 0xF) && D_03004016 != 0) {
        A *a = D_030001C8;
        s32 v = a->unk4;
        if (sub_080193AC(v, 600) <= 0x62)
            a->unk4 = v + 600;
        sub_0801835C(3, 0x3F, 0);
        D_03000A18->unkC |= 0x100;
        D_03004016--;
    }
    sub_0801AF24(D_030005CC, D_08031580, sub_08000D58(1));
    sub_080006FC(D_030005CC, -1, 13, 14, 0);
    sub_0801AF24(D_030005CC, D_08031584, 0x23, sub_08000D58(0x57));
    sub_080006FC(D_030005CC, -1, 14, 14, 0);
}
