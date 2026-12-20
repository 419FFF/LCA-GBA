#include "common.h"

typedef struct { s32 x, y; } Pt;
extern u8 D_03003FB2[2][6];
struct O { u8 pad[0x78]; s32 row; s32 col; };
Pt sub_0800B288(struct O *o) {
    u8 i, j;
    Pt r;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 6; j++) {
            if (D_03003FB2[i][j] == 0) {
                r.x = i * 18;
                r.y = j * 18 + 40;
                o->row = i;
                o->col = j;
                D_03003FB2[i][j] = 1;
                return r;
            }
        }
    }
    r.x = 18;
    r.y = 40;
    return r;
}
