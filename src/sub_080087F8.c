#include "common.h"

extern void sub_08015510(void);
void sub_080087F8(u8 *a) {
 u8 **root=(u8 **)0x03000A18; u8 *p=*root;
 if(a[0]==p[0x12]) return;
 p[0x12]=a[0]; sub_08015510();
}
