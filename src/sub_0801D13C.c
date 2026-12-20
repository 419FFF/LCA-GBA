#include "common.h"

extern void *sub_0801D9F0(void *, int); extern void sub_0801AE94(void *, int, int); void *sub_0801D13C(void *a,int index){int n=index*88;void *p,*q;p=sub_0801D9F0(a,n+12);if(p==0)return 0;q=(char *)p+12;*(int *)p=0;*(int *)((char *)p+4)=index;*(void **)((char *)p+8)=q;sub_0801AE94(q,0,n);return p;}
