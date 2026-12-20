#include "common.h"

typedef struct { u32 flags; u8 pad[0x24]; u32 *key; u8 pad2[0x50]; } E;
typedef struct { u8 pad[0x28]; s32 count; s32 idx; } G;
extern G D_030047DC;
extern E D_0300530C[];
void sub_08018494(u32 *p) {
    E *q;
    if (p) {
        E *e = D_0300530C + D_030047DC.idx;
        s32 n = D_030047DC.count;
        for (; n != 0; n--, e++) {
            if (e->key == p) { q = e; goto done; }
        }
        *p = 1;
    }
    q = 0;
done:
    if (q) {
        if (q->flags & 2) q->flags &= ~2;
        *p = q->flags;
    }
}
void sub_08018438(u32 *p) {
    E *q;
    if (p) {
        E *e = D_0300530C + D_030047DC.idx;
        s32 n = D_030047DC.count;
        for (; n != 0; n--, e++) {
            if (e->key == p) { q = e; goto done; }
        }
        *p = 1;
    }
    q = 0;
done:
    if (q) {
        if (!(q->flags & 2)) q->flags |= 2;
        *p = q->flags;
    }
}
