#include "common.h"

extern u8 D_030042CE;
extern u16 D_030042CC;
extern char D_030005CC[];
extern char *sub_08000410(s32, u8);
extern void sub_0801AF24(char *, char *);
extern void sub_080006FC(char *, s32, s32, s32, s32);

void sub_08014104(void)
{
    char *str = sub_08000410(0x67, D_030042CE);
    sub_0801AF24(D_030005CC, str);
    sub_080006FC(D_030005CC, -1, 14, 14, 0);
    if (D_030042CE == 0)
    {
        if ((s32)D_030042CC++ >= 900.0)
        {
            D_030042CE++;
            D_030042CC = 0;
        }
    }
    else
    {
        if ((s32)D_030042CC++ >= 420.0)
        {
            D_030042CE++;
            if (D_030042CE > 0x29)
                D_030042CE -= 3;
            D_030042CC = 0;
        }
    }
}
