#include "common.h"

struct S { u8 pad[0x125]; u8 a; u8 pad2[0x13]; u8 b; };
extern struct S *D_030032B8;
void sub_08008594(u8 *p) {
    D_030032B8->a = *p;
    if (*p & 8) {
        D_030032B8->b = 0;
    }
}
