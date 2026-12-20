#include "common.h"

extern u16 D_03003D20;
extern u8 *D_030032CC;
void sub_08004CEC(void *arg) {
    u16 i = D_03003D20++;
    *(void **)(D_030032CC + ((u32)i << 3) + 4) = arg;
}
extern void sub_0800431C(void *, u32, u32);
void sub_08006390(u8 *obj) {
    if (obj[0x127] != 0) {
        *(u32 *)(obj + 0x64) = (*(u32 *)(obj + 0x64) & 0xFFFEFFFF) | 0x08000000;
        obj[0x128] = 0x0B;
        sub_0800431C(obj, 0x219, 0);
    }
}
extern void sub_08003474(void *);
void sub_080063D0(u8 *obj) {
    u32 val = *(u32 *)(obj + 0x6C);
    u32 bit = val & 4;
    *(u32 *)(obj + 0x6C) = val - 1;
    if (bit)
        *(u32 *)(obj + 0xD0) = *(u32 *)(obj + 0x70);
    else
        *(u32 *)(obj + 0xD0) = bit;
    if (*(u32 *)(obj + 0x6C) == 0)
        sub_08003474(obj);
}
extern u8 *D_030032B8;
extern u32 *D_030001C4;
extern void sub_080116A4(void *, u32);
void sub_08007E74(u8 *arg) {
    if ((s32)D_030001C4[arg[0]] >= arg[1])
        sub_080116A4(D_030032B8 + 0xE4, arg[2]);
}
