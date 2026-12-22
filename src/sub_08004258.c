#include "common.h"

typedef struct { u16 attr0, attr1, attr2, affineParam; } OamEntry;
#define OAM_MATRIX_PARAMS 4                     /* each affine matrix spans four OAM entries */
extern u8 D_030032AC;
extern OamEntry D_030001CC[];                   /* OAM buffer */
extern u16 D_030032D4[];                        /* affine matrix parameters */
extern u32 D_030032CC, D_030032C8;              /* unsorted and depth-sorted draw lists */
extern u16 D_03003D1C;                          /* affine matrices used */
extern u16 D_03003D1E, D_03003D20;              /* sorted and unsorted draw list lengths */
extern u16 D_03003D22;                          /* next free OBJ tile */
void sub_08019350(s32 *, void *, s32);          /* CpuFastSet */
void sub_08003F30(void);                        /* sort the draw list */
void sub_08003FBC(void *, u32, u16);            /* build OAM entries from a draw list */

/* Rebuilds the OAM buffer for this frame from the two draw lists and the affine matrices. */
void sub_08004258(void) {
    u16 i;
    s32 fill;
    D_030032AC = D_03003D22 = D_03003D1C = 0;
    fill = 0xA0;                                /* Y = 160 puts unused sprites off screen */
    sub_08019350(&fill, D_030001CC, 0x01000100);
    sub_08003F30();
    sub_08003FBC(D_030001CC, D_030032CC, D_03003D20);
    sub_08003FBC(&D_030001CC[64], D_030032C8, D_03003D1E);
    for (i = 0; i < D_03003D1C * OAM_MATRIX_PARAMS; i += OAM_MATRIX_PARAMS) {
        D_030001CC[i].affineParam = D_030032D4[i];
        D_030001CC[i + 1].affineParam = D_030032D4[i + 1];
        D_030001CC[i + 2].affineParam = D_030032D4[i + 2];
        D_030001CC[i + 3].affineParam = D_030032D4[i + 3];
    }
}
