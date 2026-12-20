#include "common.h"

extern u8 *D_030032B0;
typedef struct {
    u8 pad[0x78];
    u32 count[4];
    u8 tail[0x10];
    u32 next;
    u8 more[0x6A];
    u16 id;
} Node;

void sub_080082D8(u8 *arg0) {
    register u8 *p = D_030032B0;
    register u8 *arg = arg0;
    while (p != 0) {
        if ((*(u16 *)(p + 0x106)) == arg[0]) {
            u32 index = (arg[1] << 2);
            u8 *base = p + 0x78;
            u32 *value = (u32 *) (base + index);
            *value -= arg[2];
        }
        p = *(u8 **) (p + 0x98);
    }
}
