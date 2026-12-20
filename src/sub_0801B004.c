#include "common.h"

extern int sub_0801D4E0(void *, void *);
int sub_0801B004(void *a, u32 *p) {
    int r;
    if (p[2] == 0) {
        p[1] = 0;
        return 0;
    }
    r = sub_0801D4E0(a, p);
    p[2] = 0;
    p[1] = 0;
    return r;
}
