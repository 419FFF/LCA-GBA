#include "common.h"

void sub_080197D8(long long *, s32 *);
void sub_08019690(s32 *);

void sub_0801A398(long long a){
    s32 x[5]; // Local array declaration
    sub_080197D8(&a, x); 
    x[1] = (x[1] == 0); // Conditional assignment based on local value
    sub_08019690(x);
}
