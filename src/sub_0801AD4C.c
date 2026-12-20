#include "common.h"

extern void sub_0801A4E4(int *, unsigned *);
extern void sub_0801A3C0(unsigned,unsigned,unsigned,unsigned long long);
void sub_0801AD4C(int a) {
 unsigned x[4];
 sub_0801A4E4(&a,x);
 sub_0801A3C0(x[0],x[1],x[2],(unsigned long long)x[3]<<30);
}
