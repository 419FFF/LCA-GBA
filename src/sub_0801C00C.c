#include "common.h"

extern double sub_0801A398(double);          /* negate */
extern int sub_0801A12C(double, double);     /* a != b */
extern int sub_0801A0E0(double, double);     /* a == b */
extern char *sub_0801C378(void *, double, int, int, int *, char **, char **); /* _dtoa_r */

/* newlib printf's cvt(): converts a double to its digit string for %e, %f and %g. */
char *sub_0801C00C(void *reent, double value, int ndigits, int flags, char *sign, int *decpt, int ch, int *length) {
    char *digits;
    char *rve;
    char *bp;
    int mode;
    char *end;
    if (ch == 'f')
        mode = 3;
    else {
        if (ch == 'e' || ch == 'E')
            ndigits++;
        mode = 2;
    }
    if ((u32)(((u32 *)&value)[0] << 31) >> 31) {
        value = sub_0801A398(value);
        *sign = '-';
    } else
        *sign = 0;
    digits = sub_0801C378(reent, value, mode, ndigits, decpt, &end, &rve);
    if ((ch != 'g' && ch != 'G') || (flags & 1)) {
        bp = digits + ndigits;
        if (ch == 'f') {
            if (*digits == '0' && sub_0801A12C(value, 0.0))
                *decpt = -ndigits + 1;
            bp += *decpt;
        }
        if (sub_0801A0E0(value, 0.0) == 0)
            rve = bp;
        while (rve < bp)
            *rve++ = '0';
    }
    *length = rve - digits;
    return digits;
}
