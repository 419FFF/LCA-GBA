#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; } Obj;
extern Obj *D_030032B8;
void sub_08008704(u8 *arg) {
    D_030032B8->pad[0] = D_030032B8->pad[0];
    *(u16 *)((u8 *)D_030032B8 + 0x10c) = (arg[1] << 8) | arg[0];
}
void sub_08003474(void);
void sub_08008720(void) {
    Obj *obj;
    obj = D_030032B8;
    if (*(u32 *)((u8 *)obj + 0x9c) != 0) {
        sub_08003474();
        obj = D_030032B8;
        *(u32 *)((u8 *)obj + 0x9c) = 0;
        *(u16 *)((u8 *)obj + 0x10c) = 0;
    }
}
void sub_080086C8(u8 *arg) {
    if (*arg) D_030032B8->flags |= 0x00010000;
    else {
        D_030032B8->flags &= 0xFFFEFFFF;
        *(u32 *)((u8 *)D_030032B8 + 0x30) = 0;
    }
}
