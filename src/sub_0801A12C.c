#include "common.h"

/* identical to sub_0801A0E0 (matched), with its names changed by decompdecomp */
typedef struct {u32 a,b;} P;
int sub_08019FB4(u32 *, u32 *);
void sub_080197D8(P *, u32 *);
int sub_0801A12C(P p,P q){u32 x[5],y[5];int t,u,r;sub_080197D8(&p,x);sub_080197D8(&q,y);t=0;if(x[0]<=1)t=1;if(!t){u=0;if(y[0]<=1)u=1;t=u;}if(t)r=1;else r=sub_08019FB4(x,y);return r;}
