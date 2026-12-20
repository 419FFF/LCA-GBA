#include "common.h"

typedef struct { u8 p[8]; u32 cnt; u8 q[0xC]; u16 a18, a1A, a1C, a1E; } G;
extern G D_030045DC;
extern vu16 D_03004604[16];
extern u16 D_03004624[2], D_0300462C[2], D_03004634[2], D_0300463C[2];
extern vu16 D_030046D4[2][16];
extern vu16 D_03004754[2][16];
extern s32 D_030046C4;

s32 sub_08017104(void) {
    s32 r = 0;
    u32 i;
    u32 t;
    if (D_030045DC.a1E != 0) D_030045DC.a1E--;
    if (D_030045DC.a1A == 0) {
        D_030045DC.a1C = D_030045DC.cnt + 1;
        t = D_030045DC.a1C & 0xF;
        if (D_030045DC.a18 == 0) {
            for (i = 0; i < 2; i++) {
                D_03004634[i] = D_0300462C[i];
                D_0300463C[i] = D_03004624[i];
            }
            for (i = 0; i < 2; i++) {
                D_030046D4[i][t] = D_0300463C[i];
                D_03004754[i][t] = D_03004634[i];
            }
            D_03004604[t] = D_030045DC.a1C;
        } else if (D_03004604[t] == (u16)(D_030045DC.cnt + 1)) {
            for (i = 0; i < 2; i++) {
                D_03004634[i] = D_03004754[i][t];
                D_0300463C[i] = D_030046D4[i][t];
            }
        } else {
            r = 1;
            D_030046C4 += 0x4000;
        }
    }
    return r | D_030045DC.a1A;
}
