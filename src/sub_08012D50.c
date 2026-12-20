#include "common.h"

extern volatile unsigned int D_0300410C;
extern volatile unsigned char D_03004110;
void sub_08012D50(void) {
 unsigned int *p = (unsigned int *)&D_0300410C;
 if (*p == 0x03005F78) return;
 *p = 0x03005F78;
 D_03004110 = 0;
}
