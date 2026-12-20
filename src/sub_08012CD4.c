#include "common.h"

extern u8 *D_03000A18; extern void sub_08002EEC(int);
void sub_08012CD4(void){D_03000A18[0x11]^=1;sub_08002EEC(D_03000A18[0x11]);}
