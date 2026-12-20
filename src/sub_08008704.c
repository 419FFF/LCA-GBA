#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; } Obj;
extern Obj *D_030032B8;
void sub_08008704(u8 *arg) {
    u16 value;
    value = (arg[1] << 8) | arg[0];
    *(u16 *)((u8 *)D_030032B8 + 0x10c) = value;
}
void sub_08003474(void);
void sub_08008720(void) {
    Obj *obj;
    u32 *p;
    obj = D_030032B8;
    p = (u32 *)((u8 *)obj + 0x9c);
    if (*p) {
        sub_08003474();
        *p = 0;
        *(u16 *)((u8 *)obj + 0x10c) = 0;
    }
}
