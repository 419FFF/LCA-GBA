#include "common.h"

extern void *sub_0801ED84(void*,int,int);
void sub_0801DEE4(void){} void sub_0801DEE8(void){}
void *sub_0801DEEC(unsigned int *a,unsigned int b){unsigned int *q;unsigned int mask;unsigned int *node;if(a[19]==0){a[19]=(unsigned int)sub_0801ED84(a,4,16);if(!a[19])return 0;}q=(unsigned int*)a[19]+b;if(*q){node=(unsigned int*)*q;*q=*node;}else{mask=1<<b;node=sub_0801ED84(a,1,(mask<<2)+0x14);if(!node)return 0;node[1]=b;node[2]=mask;}node[4]=0;node[3]=0;return node;}
void sub_0801DF44(unsigned int*a,unsigned int*b){unsigned int *slot,*node;if(b){slot=(unsigned int*)a[19]+b[1];node=(unsigned int*)*slot;*slot=*node;*node=(unsigned int)b;}}
