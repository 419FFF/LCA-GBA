#include "common.h"

typedef struct { u8 pad[0x78]; u32 count[4]; u8 tail[0x10]; u32 next; u8 more[0x6A]; u16 id; } Node;
typedef struct { u8 pad[0x20]; s32 x; u8 gap[4]; s32 y; u8 rest[0x3C]; u32 flags; } Sprite;
typedef struct { u8 pad[0xD0]; u32 pending; u8 gap[0x2C]; u16 timer; } Obj;
extern Node *D_030032B0;
extern u8 *D_03000A18;
extern u32 *D_03003D3C;
extern u8 *D_03003D40;
extern void sub_080116A4(void *, u32);
extern void sub_08003474(void *);
void sub_0800825C(u8 *a) { Node *n=D_030032B0; while(n){ if(n->id==a[0]) n->count[a[1]]=a[2]; n=(Node *)n->next; } }
void sub_0800AE04(Sprite *p) { s32 x=p->x; s32 y=p->y; s32 tx=((x>>8)+4)>>3; s32 ty=((y>>8)+4)>>3; s32 idx=((tx+ty)>>1)+(*((s32 *)((u8 *)D_03003D3C)+4))*(tx-ty); u8 v=D_03003D40[idx]; if(v&0x80) p->flags|=0x400; else p->flags&=~0x400; return (void *)2; }
void sub_08011464(Obj *p) { if ((*(u32 *)(D_03000A18+0x0C)&0x10)==0) sub_08003474(p); if(p->pending){p->timer++; if(p->timer>0x21){p->pending=0;p->timer=0;}} }
void sub_0800A718(u8 index) { }
