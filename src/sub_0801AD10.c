#include "common.h"

extern void sub_0801A4E4(int *, int *);
extern void sub_0801A42C(int *);

void sub_0801AD10(int a) {
    // x[5] is used to hold the local state, matching the best attempt structure.
    int x[5]; 
    x[4] = a;
    sub_0801A4E4(&x[4], x);
    x[1] = !x[1]; // Boolean normalization/toggle
    sub_0801A42C(x);
}
