#include "common.h"

typedef struct { u8 pad[0x20]; s32 x; u8 gap[4]; s32 y; u8 rest[0x3c]; u32 flags; } Sprite;
extern u32 *D_03003D3C; extern u8 *D_03003D40;
s32 sub_0800AE04(Sprite *p) {
 s32 a,b,c,d,e,tmp; u8 t;
 a=p->x; b=p->y; tmp=a>>8; tmp+=4; a=tmp>>3; tmp=b>>8; tmp+=4; b=tmp>>3;
 c=(a+b)>>1; d=a-b; e=c+D_03003D3C[1]*d; t=D_03003D40[e];
 if(t&128)p->flags|=1024; else p->flags&=~1024; return 2;
}
