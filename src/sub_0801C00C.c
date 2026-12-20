#include "common.h"

extern double sub_0801A398(double);
extern int sub_0801A12C(double, double);
extern int sub_0801A0E0(double, double);
extern char *sub_0801C378(void *, double, int, int, int *, char **, char **);

char *sub_0801C00C(void *data, double value, int ndigits, int flags, char *sign, int *decpt, int ch, int *length) {
    char *s;
    char *rve;
    char *bp;
    int mode;
    char *p;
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
    s = sub_0801C378(data, value, mode, ndigits, decpt, &p, &rve);
    if ((ch != 'g' && ch != 'G') || (flags & 1)) {
        bp = s + ndigits;
        if (ch == 'f') {
            if (*s == '0' && sub_0801A12C(value, 0.0))
                *decpt = -ndigits + 1;
            bp += *decpt;
        }
        if (sub_0801A0E0(value, 0.0) == 0)
            rve = bp;
        while (rve < bp)
            *rve++ = '0';
    }
    *length = rve - s;
    return s;
}
