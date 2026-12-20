#include "common.h"

extern void sub_080197D8(void*,void*);
extern void* sub_080198B0(void*,void*,void*);
extern void sub_08019690(void*);

// f is a local array to hold intermediate results, mimicking the stack usage.
void __muldf3(u32 a, u32 b, u32 c, u32 d) {
    // Allocate space for 4 inputs + intermediates (19 elements used in best attempt)
    u32 f[19]; 
    u32 *p;

    // Initialize the first four slots with arguments a, b, c, d.
    f[15] = a;
    f[16] = b;
    f[17] = c;
    f[18] = d;

    // 1. sub_080197D8(f+15, f) -> (a * b) stored at f[15]
    sub_080197D8(f + 15, f);

    // 2. sub_080197D8(f+17, p=f+5) -> ((a*b) * c) stored at f[17], result pointer in p
    sub_080197D8(f + 17, p = f + 5);

    // 3. sub_08019690(sub_080198B0(f, p, f+10)) -> (((a*b)*c) * d)
    // The arguments for the final call are complex: (f), (p), and (f+10).
    // We rely on the compiler to correctly pass these three pointers/addresses.
    sub_08019690(sub_080198B0(f, p, f + 10));
}
