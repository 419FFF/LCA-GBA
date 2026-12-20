#include "common.h"

extern void _call_via_r0_08019370(void (*)(void));
void sub_08018084(void) {
    u32 *base = (u32 *)0x030047DC;
    void (*callback)(void) = (void (*)(void))base[9];
    _call_via_r0_08019370(callback);
}
