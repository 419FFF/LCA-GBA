#include "common.h"

#define OBJ_FLAG_SORT_WITH_GROUND 0x20
#define OBJ_FLAG_UNDER_RIDER 0x2000000

struct Object;
struct Ground { u8 unk0[0xB8]; struct Object *object; };
struct Object {
    u8 unk0[0x20]; s32 x; u8 unk24[4]; s32 z; u8 unk2C[0x38]; u32 flags; u8 unk68[0x40];
    struct Ground *ground; u8 unkAC[0xC]; struct Object *carrier;
};
struct SortEntry { s32 depth; struct Object *object; };
extern struct SortEntry *D_030032C8;   /* draw order list */
extern u16 D_03003D1E;                 /* number of entries in it */

/* Computes each listed object's draw depth (z - x), placing it relative to what it stands on or is carried by. */
void sub_08003AE0(void) {
    u16 i;
    for (i = 0; i < D_03003D1E; i++) {
        struct Object *obj = D_030032C8[i].object;
        s32 depth;
        if (obj->flags & OBJ_FLAG_SORT_WITH_GROUND) {
            struct Object *below = obj->ground->object;
            if (below != NULL) {
                if (below->flags & OBJ_FLAG_UNDER_RIDER)
                    depth = obj->z - obj->x;
                else
                    depth = below->z - below->x - 2;
            } else
                depth = obj->z - obj->x;
            D_030032C8[i].depth = depth + 1;
        } else {
            struct Object *carrier = obj->carrier;
            if (carrier != NULL)
                depth = carrier->z - carrier->x - 2;
            else
                depth = obj->z - obj->x;
            D_030032C8[i].depth = depth;
        }
    }
}
