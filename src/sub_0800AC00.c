#include "common.h"

typedef struct {u32 a,b;} Pair;
Pair sub_0800AC00(Pair **p){Pair *q=*p;Pair t=*q;*p=q+1;return t;}
extern void sub_0801AE34(void*,u32,u32);
void sub_0800AC2C(u8 index,void *dst){u8 *g=*(u8**)0x03000A18;u32 a=*(u32*)(g+0x17c);u32 *table=*(u32**)(g+0x18c);sub_0801AE34(dst,a+table[index],0x20);}
void sub_0800AC60(u8 index,void *dst){u8 *g=*(u8**)0x03000A18;u32 a=*(u32*)(g+0x17c);u32 *table=*(u32**)(g+0x18c);sub_0801AE34(dst,a+table[index]+0x20,8);}
