#include "common.h"

extern int sub_0801ECEC(int,int); extern volatile int D_030001C0;
int sub_0801EE14(int *a,int b,int c){int r;D_030001C0=0;r=sub_0801ECEC(b,c);if(r==-1&&D_030001C0)*a=D_030001C0;return r;}
void sub_0801EE40(void){}
int sub_0837002A(void){return 0;}
int sub_0801ECEC(int a,int b){*(int *)(b+4)=0x2000;return 0;}
