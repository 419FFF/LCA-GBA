#include "common.h"

void sub_0801DF44(void *arg0, void *arg1) {
    if (arg1 != NULL) {
        u32 index = *(u32 *)(arg1 + 4);
        u32 table_base = *(u32 *)(arg0 + 0x4C);
        u32 slot = (index * 4) + table_base;
        
        u32 old_next = *(u32 *)slot;
        *(u32 *)(arg1 + 0) = old_next;
        *(u32 *)slot = (u32)arg1;
    }
}
