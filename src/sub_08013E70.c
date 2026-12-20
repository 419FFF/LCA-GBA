#include "common.h"

extern u8 *D_03000A18; extern void sub_08002F44(int); extern void sub_08002F80(void);
void sub_08013E70(void){D_03000A18[0x11]^=1;if(D_03000A18[0x11])sub_08002F44(6);else sub_08002F80();}
