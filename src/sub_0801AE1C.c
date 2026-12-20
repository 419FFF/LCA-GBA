#include "common.h"

typedef struct { int low, high; } DIS;
typedef union { DIS s; long long ll; } DIU;
long long sub_0801AE1C(long long u) {
 DIU w, uu;
 uu.ll = u;
 w.s.low = -uu.s.low;
 w.s.high = -uu.s.high - ((unsigned)w.s.low > 0);
 return w.ll;
}
