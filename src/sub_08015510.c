#include "common.h"

struct Game { u8 unk0[0x12]; u8 particleType; };
extern struct Game *D_03000A18;
extern u8 D_0300652C;          /* particles exist */
extern u32 D_03004314[];       /* the particle objects */
extern void sub_08003474(u32); /* destroy object */
extern void sub_080153BC(s32); /* spawn particles with an animation */

#define DESTROY_PARTICLES() do { \
    if (D_0300652C != 0) { \
        u16 i; \
        for (i = 0; i < 8; i++) sub_08003474(D_03004314[i]); \
    } \
    D_0300652C = 0; } while (0)

/* Replaces the background particles with the set matching the current particle type (0 = none). */
void sub_08015510(void) {
    switch (D_03000A18->particleType) {
    case 0:
        DESTROY_PARTICLES();
        break;
    case 1:
        DESTROY_PARTICLES();
        sub_080153BC(0x1E1);
        break;
    case 2:
        DESTROY_PARTICLES();
        sub_080153BC(0x1E2);
        break;
    case 3:
        DESTROY_PARTICLES();
        sub_080153BC(0x1E3);
        break;
    }
}
