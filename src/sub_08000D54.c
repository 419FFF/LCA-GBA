#include "common.h"

void sub_08000D54(void){}
extern void sub_08000410(int, unsigned int);
void sub_08000D58(unsigned int a){sub_08000410(0x68,(u16)a);}
extern void sub_0801AE94(void *, int, int);
volatile unsigned short *D_03000A34;
volatile unsigned int **D_03000A18;
void sub_08000D6C(void){int i;sub_0801AE94((void*)0x03000A34,0,0x2854);for(i=0;i<=9;i++){D_03000A34[i*4+2]|=0xffff;D_03000A34[i*4+3]|=0xffff;} {unsigned int *p=*D_03000A18; *((unsigned int*)((char*)p+0x164))=*(unsigned int*)((char*)p+0x84+0x34*((unsigned char)p[5]));}}
volatile unsigned short *D_03006554;
volatile unsigned char *D_030009CC;
volatile unsigned char *D_0801EF58;
int sub_08000DC8(void){if(*D_03006554==0){unsigned char i=*D_030009CC;(*D_030009CC)++;return D_0801EF58[i];}return 0x17;}
