#include "common.h"

extern void sub_080197D8(void *, void *);
extern void sub_08019374(void *, void *);
extern s32 sub_0801AD34(u32,u32,u32,u32);
extern volatile u8 D_0300407C;
extern volatile u32 *D_03004078;
extern const u64 D_0803158C[];
s32 sub_0801A3E8(u32 a,u32 b) {
 u32 input[2];u32 out[5];u32 x,y,z;
 input[0]=a;input[1]=b;sub_080197D8(input,out);
 x=out[3];y=out[4];z=(y<<2)|(x>>30);
 if((x&0x3fffffff)!=0)z|=1;
 return sub_0801AD34(out[0],out[1],out[2],z);
}
s32 sub_0801A6DC(u32 a,u32 b) {
 u32 args[2];u32 x[4];u32 y[4];u32 z[4];
 args[0]=a;args[1]=b;sub_0801A4E4(args,x);sub_0801A4E4(args+1,y);
 sub_0801A560(x,y,z);return sub_0801A42C(z);
}
void sub_08011644(u32 *s) {
 u8 *p;u32 n;u32 i;const u64 *table;
 p=(u8 *)s[2];s[4]++;D_0300407C=0;n=*p++;if(!n)return;
 table=D_0803158C;
 while(n){sub_08019374(p,(void *)(u32)table[n*9]);
 if(D_0300407C){D_0300407C=0;return;}i=D_03004078[n];p+=i;n=*p++;}
}
void sub_080115E8(u32 *s,u8 *p) {
 u32 a,b,n;const u64 *table;
 s[0]=(u32)p;p+=4;s[1]=(u32)p;a=*(u16 *)p;b=*(u16 *)(p+2);
 s[2]=s[0]+b;p=(u8 *)(s[0]+a);s[3]=0;s[4]=0;
 ((u8 *)s)[20]=0;((u8 *)s)[21]=0;n=*p++;table=D_0803158C;
 while(n){sub_08019374(p,(void *)(u32)table[n*9]);p+=D_03004078[n];n=*p++;}
}
