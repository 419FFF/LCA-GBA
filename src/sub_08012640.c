#include "common.h"

extern unsigned char *D_03000A18; extern void sub_08003474(void*); extern unsigned int D_03005F90,D_0300410C,D_030005CC; extern void sub_08000D58(int); extern void sub_0801AF24(void*,void*,int); extern void sub_080006FC(void*,int,int,int);
unsigned char sub_08012640(unsigned char*p){unsigned char n=0;while(*p!=0x20&&*p!=0){p++;n++;}return n;}
void sub_08012660(void*a){unsigned int f;f=*(unsigned int*)(D_03000A18+12);if((f&8)==0)sub_08003474(a);}
void sub_08013DD8(void){}
