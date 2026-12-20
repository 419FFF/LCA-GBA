#include "common.h"

int sub_0801AFC0(const char *str)
{
    const char *start = str;
    if (((unsigned)str & 3) == 0) {
        unsigned *aligned = (unsigned *)str;
        while (!(((*aligned + 0xFEFEFEFF) & ~*aligned) & 0x80808080))
            aligned++;
        str = (const char *)aligned;
    }
    while (*str)
        str++;
    return str - start;
}
