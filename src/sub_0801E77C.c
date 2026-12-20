#include "common.h"

extern double D_0840A784[];
extern double sub_08019B84(double, double);
double sub_0801E77C(int n)
{
    double r = 1.0;
    if (n < 24)
        return D_0840A784[n];
    while (n > 0) {
        r = sub_08019B84(r, 10.0);
        n--;
    }
    return r;
}
