#include "common.h"

struct E { u8 pad[0x78]; s32 r[8]; struct E *next; u8 pad2[0xA8 - 0x9C]; struct E *owner; };
extern struct E *D_030032B0;
extern struct E *D_030032B8;
extern s32 *D_030001C4;
extern s32 *D_030001C8;
void sub_08006D64(u8 *cmd) {
    struct E *e = D_030032B0;
    while (e != 0) {
        if (D_030032B8 == e->owner) {
            switch (cmd[2]) {
            case 0:
                e->r[cmd[0]] = D_030032B8->r[cmd[1]];
                break;
            case 1:
                e->r[cmd[0]] = D_030001C4[cmd[1]];
                break;
            case 2:
                e->r[cmd[0]] = D_030001C8[cmd[1]];
                break;
            case 3:
                e->r[cmd[0]] = D_030032B8->owner->r[cmd[1]];
                break;
            }
        }
        e = e->next;
    }
}
