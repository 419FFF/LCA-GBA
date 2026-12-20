#include "common.h"

s32 sub_080193AC(s32, s32);
s32 sub_08019488(s32, s32);
s32 sub_0801C100(char *out, s32 n, char c) {
    char buf[0x134];
    char *d;
    char *s;
    d = out;
    *d++ = c;
    if (n < 0) {
        n = -n;
        *d++ = '-';
    } else {
        *d++ = '+';
    }
    s = buf + 0x134;
    if (n > 9) {
        do {
            char *t = --s;
            *t = sub_08019488(n, 10) + '0';
            n = sub_080193AC(n, 10);
        } while (n > 9);
        *--s = n + '0';
        while (s < buf + 0x134) *d++ = *s++;
    } else {
        *d++ = '0';
        *d++ = n + '0';
    }
    return d - out;
}
