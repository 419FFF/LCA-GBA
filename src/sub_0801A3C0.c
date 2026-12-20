#include "common.h"

typedef struct {u32 a,b;} Pair;
extern u64 sub_08019690(u32 *);
u64 sub_0801A3C0(u32 a,u32 b,u32 c,Pair frac){u32 x[5]; x[0]=a;x[1]=b;x[2]=c;x[3]=frac.a;x[4]=frac.b;return sub_08019690(x);}
