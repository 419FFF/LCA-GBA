#include "common.h"

#define BUF ((u16 *)0x03004080)
#define REMAP(t) { hi = t & 0xFC00FC00; t &= 0x03FF03FF; t = (pal2[(u16)t] + (pal2[t >> 16] << 16)) | hi; }
#define COPY_BOTH(s) \
    if (flag) { \
        for (; i < rowEnd; i++) { \
            int k; \
            for (k = c0; k < c1; k++) { \
                u32 v, hi; \
                v = *s++; \
                hi = v & 0xFC00FC00; \
                v &= 0x03FF03FF; \
                *d++ = (pal2[(u16)v] + (pal2[v >> 16] << 16)) | hi; \
            } \
            s += skip; d += dstep; \
        } \
    } else { \
        for (; i < rowEnd; i++) { \
            int k; \
            for (k = c0; k < c1; k++) *d++ = *s++; \
            s += skip; d += dstep; \
        } \
    }

void sub_08011710(u16 *dst, u16 *hdr, int x, int y, int pitch, u16 *pal2, int off)
{
    u16 w;
    int h, xf, yf;
    u32 *base, *gfx, *map;
    int stride8, pitch8, half, col, ty, tx;

    w = *hdr++;
    h = *hdr;
    hdr += 3;
    base = (u32 *)hdr;
    gfx = base + h * w;
    map = base;
    stride8 = pitch - 8;
    pitch8 = pitch * 8;
    half = pitch / 2;
    yf = y & 7;
    ty = -yf;
    xf = x & 7;
    dst -= xf + yf * pitch;
    map += x / 8 + (y / 8) * w;
    ty += off * 8;
    dst += pitch8 * off;
    map += off * w;
    tx = -xf;
    for (col = 0; col <= 5; col++) {
        int i, rowEnd, c0, skip, c1;
        u32 *d;
        u32 tile, flag;
        int dstep;
        i = 0; rowEnd = 8; c0 = 0; skip = 0; c1 = 4;
        d = (u32 *)dst;
        tile = *map;
        flag = tile & 0x800000;
        dstep = stride8 / 2;
        if (pal2 == 0) flag = 0;
        tile &= 0xFF7FFFFF;
        if (ty < 0) { i = -ty; d = (u32 *)dst + i * half; }
        if (ty + 8 > 28) rowEnd = 28 - ty;
        if (tx < 0) { c0 = -tx / 2; d += c0; skip = c0; dstep += c0; }
        if (tx + 8 > 39) { c1 -= (tx - 31) / 2; skip = 4 - (c1 - c0); dstep += skip; }
        if (tile & 0xFF000000) {
            if ((tile >> 24) == 0xFF) {
                u32 v, hi;
                v = (u16)tile | (tile << 16);
                if (v) {
                    if (flag) REMAP(v);
                    for (; i < rowEnd; i++) {
                        int k;
                        for (k = c0; k < c1; k++) *d++ = v;
                        d += dstep;
                    }
                }
            } else {
                u32 *s = gfx + ((tile >> 24) - 1) * 32;
                s += c0 + i * 4;
                COPY_BOTH(s)
            }
        } else {
            u8 *p;
            u16 n, hb;
            p = (u8 *)base + tile;
            n = *(u16 *)p;
            hb = n >> 8;
            p += 2;
            n &= 0xFF;
            if (n == 0) {
                u32 *s = (u32 *)(p + 2);
                s += c0 + i * 4;
                COPY_BOTH(s)
            } else if (n == 2) {
                u16 *b = BUF;
                u32 *s;
                u8 c, cnt;
                c = *p++;
                while (c) {
                    cnt = *p++;
                    if (c == 1) {
                        u16 val = *(u16 *)p; p += 2;
                        for (; cnt; cnt--) *b++ = val;
                    } else {
                        u16 *q = (u16 *)p;
                        for (; cnt; cnt--) *b++ = *q++;
                        p = (u8 *)q;
                    }
                    c = *p++;
                }
                s = (u32 *)BUF + (c0 + i * 4);
                COPY_BOTH(s)
            } else if (n == 1) {
                u32 fv = *(u16 *)p;
                u32 *s;
                u16 cnt;
                int k;
                fv += fv << 16;
                p += 2;
                s = (u32 *)BUF;
                for (k = 0; k < 16; k++) { *s++ = fv; *s++ = fv; }
                for (cnt = hb & 0x7F; cnt; cnt--) {
                    u8 a = *p++;
                    u8 sz = *p++;
                    u16 val = *(u16 *)p;
                    u16 *q;
                    int ww, hh, r, st;
                    u16 cc;
                    p += 2;
                    if (a & 0x80) {
                        a &= 0x3F;
                        q = BUF + a;
                        ww = sz;
                        ww &= 15;
                        hh = sz >> 4;
                        hh &= 15;
                        st = 8 - ww;
                        for (r = 0; r < hh; r++) {
                            for (cc = 0; cc < ww; cc++) *q++ = val;
                            q += st;
                        }
                    } else {
                        a &= 0x3F;
                        q = BUF + a;
                        ww = sz;
                        ww &= 15;
                        hh = sz >> 4;
                        hh &= 15;
                        st = 8 - ww;
                        for (r = 0; r < hh; r++) {
                            for (cc = 0; cc < ww; cc++) *q++ = val + cc;
                            val += 0x20;
                            q += st;
                        }
                    }
                }
                if (hb & 0x80) {
                    u8 m = *p++;
                    u8 *idx = p;
                    u16 *q;
                    p += m;
                    if ((m + 1) & 1) p++;
                    q = (u16 *)p;
                    for (; m; m--) { BUF[*idx] = *q; q++; idx++; }
                }
                s = (u32 *)BUF + (c0 + i * 4);
                COPY_BOTH(s)
            } else {
                u16 *pal = (u16 *)p;
                u8 *src = (u8 *)(pal + hb);
                src += c0 + i * 4;
                if (flag) {
                    for (; i < rowEnd; i++) {
                        int k;
                        for (k = c0; k < c1; k++) {
                            u32 v, hi;
                            v = *src++;
                            v = pal[v & 15] + (pal[(v >> 4) & 15] << 16);
                            REMAP(v);
                            *d++ = v;
                        }
                        src += skip;
                        d += dstep;
                    }
                } else {
                    for (; i < rowEnd; i++) {
                        int k;
                        for (k = c0; k < c1; k++) {
                            u8 b = *src++;
                            *d++ = pal[b & 15] + (pal[(b >> 4) & 15] << 16);
                        }
                        src += skip;
                        d += dstep;
                    }
                }
            }
        }
        tx += 8;
        dst += 8;
        map++;
    }
}
