#include "common.h"

typedef struct { u8 pad[8]; u32 unk8; } A;
typedef struct { u8 pad[0x64]; u32 unk64; } B;
typedef struct { u8 pad[0x1BC]; s32 unk1BC; } C;
extern u16 D_030009D0;
extern u32 *D_03005EC0[];
extern u8 D_0300328C[];
extern A *D_03000A18;
extern B *D_03000A1C;
extern C *D_030001C4;
extern void sub_0801835C(s32, s32, s32);

void CheckCheatCodes(void) {
    u16 i = 0;
    if (D_030009D0 != 0) {
        while (D_03005EC0[i] != 0) {
            if (D_030009D0 & D_03005EC0[i][D_0300328C[i]]) {
                D_0300328C[i]++;
                if (D_03005EC0[i][D_0300328C[i]] == 0) {
                    A *a;
                    D_0300328C[i]++;
                    a = D_03000A18;
                    if (a->unk8 & D_03005EC0[i][D_0300328C[i]]) {
                        a->unk8 &= ~D_03005EC0[i][D_0300328C[i]];
                    } else {
                        a->unk8 |= D_03005EC0[i][D_0300328C[i]];
                        sub_0801835C(3, 0x3F, 0);
                    }
                    D_0300328C[i] = 0;
                }
            } else {
                D_0300328C[i] = 0;
            }
            i++;
        }
        if (!(D_03000A1C->unk64 & 0x200)) {
            A *a = D_03000A18;
            if (a->unk8 & 0x800) {
                D_030001C4->unk1BC = 1;
                a->unk8 &= 0xFFFFF7FF;
            }
        }
    }
}
