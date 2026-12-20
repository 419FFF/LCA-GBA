#include "common.h"

typedef struct {u8 pad0[8];u32 f8;u32 fC;u8 pad[0xDC-0x10];} Q;
extern u8 *D_03000A18; extern u8 D_03005F8C,D_03004110,D_03004348,D_03004349;
extern void sub_0801AE94(void *, s32,s32);
void sub_08016328(void) { int v; sub_0801AE94(D_03000A18+0xDC,0,0x44); D_03004348=(D_03004349=0); ((Q*)D_03000A18)->f8=0; D_03005F8C=1; D_03000A18[0x25]=(v=1); D_03000A18[0x26]=v; v=0; ((Q*)D_03000A18)->fC=0; D_03004110=v; }
