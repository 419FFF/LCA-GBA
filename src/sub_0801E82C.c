#include "common.h"

typedef struct { u8 pad0[0xC]; u16 flags; s16 fd; u8 pad10[0x40]; s32 offset; void *data; } File;
extern s32 sub_0801EE98(void *, s32, s32, s32);
s32 sub_0801E82C(File *fp, s32 buf, s32 n)
{
    s32 tmp;
    s32 ret = sub_0801EE98(fp->data, fp->fd, tmp = buf, n);
    if (ret >= 0) {
        fp->offset += ret;
    } else {
        s32 mask = ~0x1000;
        tmp = fp->flags;
        mask &= tmp;
        fp->flags = mask;
    }
    return ret;
}
