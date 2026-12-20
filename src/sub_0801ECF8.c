#include "common.h"

int sub_0801ECF8(void) { return -1; }
extern int sub_0801ECEC(int, int);
extern volatile int D_030001C0;
int sub_0801EE14(int *a, int b, int c) {
 int r;
 D_030001C0=0;
 r=sub_0801ECEC(b,c);
 if (r == -1 && D_030001C0) *a=D_030001C0;
 return r;
}
void sub_0801EE40(void) { swi(0xAB); }
