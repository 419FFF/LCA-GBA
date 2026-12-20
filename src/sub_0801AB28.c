#include "common.h"

/* identical to sub_0801AB70 (matched), with its names changed by decompdecomp */
void sub_0801A4E4(u32 *, u32 *);
int sub_0801A98C(u32 *, u32 *);
int sub_0801AB28(u32 a, u32 b){u32 p=a,q=b;u32 x[4],y[4];int t,u,r;sub_0801A4E4(&p,x);sub_0801A4E4(&q,y);t=0;if(x[0]<=1)t=1;if(!t){u=0;if(y[0]<=1)u=1;t=u;}if(t)r=-1;else r=sub_0801A98C(x,y);return r;}
