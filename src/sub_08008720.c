#include "common.h"

typedef struct { u8 pad[0x64]; u32 flags; } Obj; extern Obj *D_030032B8; extern void sub_08003474(void);
void sub_08008720(void) {
 if(*(u32 *)((u8 *)D_030032B8+0x9c)!=0) {
  Obj *obj;
  sub_08003474();
  obj=D_030032B8;
  *(u32 *)((u8 *)obj+0x9c)=0;
  *(u16 *)((u8 *)obj+0x10c)=0;
 }
}
