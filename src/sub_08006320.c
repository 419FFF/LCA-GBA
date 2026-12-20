#include "common.h"

extern void sub_08005268(void *,void *); void sub_08006320(void *arg){void *p=*(void **)0x03000A1C;void *q=(u8 *)p+0x20;u16 v=*(u16 *)((u8 *)*(void **)0x03000A18+0x34);if(v){*(u32 *)((u8 *)arg+0x34)=0;*(u32 *)((u8 *)arg+0x30)=0;*(u32 *)((u8 *)arg+0x2c)=0;}else{sub_08005268(arg,q);}}
