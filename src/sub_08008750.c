#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; u8 rest[0x98]; u16 val; } Obj;
extern Obj *D_030032B8;
void sub_08008704(u8 *arg) { D_030032B8->val = arg[0] | (arg[1] << 8); }
void sub_08003474(void);
void sub_08008720(void) {
    if (*(u32 *)((u8 *)D_030032B8 + 0x9c) != 0) {
        sub_08003474();
        *(u32 *)((u8 *)D_030032B8 + 0x9c) = 0;
        D_030032B8->val = 0;
    }
}
void sub_080086C8(u8 *arg) {
    if (*arg == 0) D_030032B8->flags |= 0x00800000;
    else D_030032B8->flags &= 0xFF7FFFFF;
}
void sub_08008750(u8 *arg) {
    if (*arg) D_030032B8->flags |= 0x01000000;
    else D_030032B8->flags &= 0xFEFFFFFF;
}
