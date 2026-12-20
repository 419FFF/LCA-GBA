#include "common.h"

extern volatile u8 D_030044CC[];
extern volatile u16 D_04000208;
extern volatile u16 D_04000200;
extern volatile u16 D_04000128;
extern u8 *D_03000A18;
extern volatile u8 D_03004348, D_03004349, D_03005F8C, D_03004110;
extern void sub_0801AE94(void *, s32, u32);
extern void sub_08016E38(s32);
extern u32 sub_08016488(void *, void *);
extern volatile u32 D_030045D0;
extern volatile u32 D_030045DC[];
extern volatile u32 D_030046C0;
extern void *D_03004684;
extern void *D_03004690;
void sub_080166EC(void) { if(D_030044CC[0]) D_030044CC[8]=1; }
void sub_08016704(void) { u16 v; D_04000208=0; v=D_04000200; D_04000200=v&0xFF3F; D_04000208=1; D_04000128=0x2003; *(volatile u32 *)((u8 *)&D_04000128-0x1C)=0xA4FB; *(volatile u16 *)((u8 *)&D_04000128-6)=0xC0; D_030044CC[8]=0; }
void sub_08016328(void) { u8 *p=D_03000A18; sub_0801AE94(p+0xDC,0,0x44); D_03004349=0; D_03004348=0; *(u32 *)(p+8)=0; D_03005F8C=1; p[0x25]=1; p[0x26]=1; *(u32 *)(p+0x0C)=0; D_03004110=0; }
void sub_08017238(void) { if(D_030045DC[3]) sub_08016E38(1); D_030046C0=D_030045D0; D_030045D0=sub_08016488(&D_03004684,&D_03004690); }
