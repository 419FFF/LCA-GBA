#include "common.h"

typedef struct { u32 flags; u8 pad[0x20]; u32 key; u8 pad2[0x54]; } E;
extern struct { u8 pad[0x28]; u32 n; u32 start; } D_030047DC;
extern E D_0300530C[];

E *sub_08017478(u32 arg0)
{
    u32 i, end, best, v, bi;
    E *p;
    if (D_030047DC.n != 0) {
        i = D_030047DC.start;
        bi = i;
        end = i + D_030047DC.n;
        if (i < end && !(D_0300530C[i].flags & 1)) {
            do {
                i++;
            } while (i < end && !(D_0300530C[i].flags & 1));
        }
        if (i == end) {
            i = bi;
            p = &D_0300530C[i];
            best = p->key;
            i++;
            if (i < end) {
                p = &D_0300530C[i];
                do {
                    v = p->key;
                    if (best > v) { bi = i; best = v; }
                    p++;
                    i++;
                } while (i < end);
            }
            if (arg0 >= best) {
                i = bi;
                goto out;
            }
            return 0;
        }
    out:
        return &D_0300530C[i];
    }
    return 0;
}
