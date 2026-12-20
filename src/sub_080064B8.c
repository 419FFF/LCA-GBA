#include "common.h"

extern void sub_080051E4(void *, void *); extern void sub_08005364(void *, void *);
void sub_080064B8(void *arg) {
    void *state = (char *)*(void **)0x03000A1C + 0x20;
    if (*(u16 *)((char *)*(void **)0x03000A18 + 0x34)) {
        *(u32 *)((char *)arg + 0x34) = 0;
        *(u32 *)((char *)arg + 0x30) = 0;
        *(u32 *)((char *)arg + 0x2C) = 0;
    } else {
        sub_080051E4(arg, state);
        sub_08005364(arg, state);
    }
}
