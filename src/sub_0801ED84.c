#include "common.h"

typedef struct { u32 prev; u32 size; } Ch;
extern void *sub_0801D9F0(void *, u32);
extern void *sub_0801AE94(void *, int, u32);
void *sub_0801ED84(void *a, u32 n, u32 m) {
    u32 *mem;
    u32 *dp;
    u32 nb;
    mem = sub_0801D9F0(a, n * m);
    if (mem == 0) return 0;
    nb = (((Ch *)((u8 *)mem - 8))->size & ~3) - 4;
    if (nb <= 36) {
        dp = mem;
        if (nb >= 20) {
            *dp++ = 0; *dp++ = 0;
            if (nb >= 28) {
                *dp++ = 0; *dp++ = 0;
                if (nb >= 36) { *dp++ = 0; *dp++ = 0; }
            }
        }
        *dp++ = 0; *dp++ = 0; *dp = 0;
    } else {
        sub_0801AE94(mem, 0, nb);
    }
    return mem;
}
