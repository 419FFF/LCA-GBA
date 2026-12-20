#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; u8 rest[0x98]; } Obj;
extern Obj *D_030032B8; extern u8 *D_03000A18; extern void sub_08015510(void);
void sub_080087F8(u8 *a) { if (D_03000A18[0x12] != a[0]) { D_03000A18[0x12]=a[0]; sub_08015510(); } }
void sub_080087B4(void) { u8 *src; u8 *dst; u32 *s; u32 *d; dst=D_03000A18+0x5C; src=(u8 *)D_030032B8+0x20; if (*((u8 *)D_030032B8+0x134)) src=*(u8 **)((u8 *)D_030032B8+0xC8)+0x0C; s=(u32 *)src; d=(u32 *)dst; d[0]=s[0]; d[1]=s[1]; d[2]=s[2]; }
void sub_08008794(void) { ((u8 *)D_030032B8)[0x12D]=((u8 *)D_030032B8)[0x129]; }
void sub_08008868(u8 *a) { if (a[0]) D_030032B8->flags |= 0x08000000; else D_030032B8->flags &= 0xF7FFFFFF; }
