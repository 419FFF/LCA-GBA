#include "common.h"

typedef struct { u8 pad0[0x10]; u32 x10; u8 x14; u8 pad15[0x33]; u8 x48; } Info;
typedef struct { u32 flags; u8 pad4[0x1C]; Info *info; u8 pad24[0x34]; u32 x58; u8 x5C[0x20]; } Obj;
typedef struct { u8 pad[0x2C]; s32 count; } Hdr;
extern Hdr D_030047DC;
extern Obj D_0300530C[];
extern void sub_08017B70(u32, void *, void *);

void sub_08018BD4(void) {
    Obj *o;
    for (o = D_0300530C; o < D_0300530C + D_030047DC.count; o++) {
        if (!(o->flags & 1)) {
            Info *i = o->info;
            if (i->x14 != 0) {
                if (o->flags & 4) {
                    o->x58 -= i->x10;
                    if (o->x58 > 0xFFFF) {
                        o->x58 = 0;
                        o->flags = 1;
                        continue;
                    }
                }
                o->flags |= 0x10;
                sub_08017B70(o->flags, &o->info->x14, &o->x5C[0]);
            }
            {
                u8 *p = (u8 *)o->info + 0x48;
                if (*p != 0) {
                    o->flags |= 0x10;
                    sub_08017B70(o->flags, p, &o->x5C[0x10]);
                }
            }
        }
    }
}
