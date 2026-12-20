#include "common.h"

typedef struct {
    u8 pad00[0x20];
    s32 x, y;
    u8 pad28[0x40];
    u32 flags;
    u8 pad6c[4];
    u32 index;
    u8 pad74[0x9E];
    u16 scale;
    u8 pad114[0x1F];
    u8 enabled;
    u8 pad134[4];
    u8 status;
} GridObject;
void *sub_08003528(s32);
extern void sub_08004924(void *, void *);
extern void sub_08002430(void);

void sub_0800252C(void) {
    u16 n;
    u16 v;
    u16 i, j;
    GridObject *p;
    n = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = sub_08003528(0);
            p->status |= 4;
            p->x = j * 0x78 + 0x3C;
            p->y = i * 0x49 + 0x24;
            p->enabled = 1;
            p->flags |= 0x300;
            p->scale = 0x100;
            sub_08004924(p, sub_08002430);
            v = n;
            p->index = n++;
        }
    }
    p = sub_08003528(0);
    p->status |= 4;
    p->x = 0x78;
    p->y = 0x48;
    p->enabled = 1;
    p->flags |= 0x300;
    p->scale = 0x100;
    sub_08004924(p, sub_08002430);
    p->index = n;
}
