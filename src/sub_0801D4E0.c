#include "common.h"

struct __siov { const void *iov_base; u32 iov_len; };
struct __suio { struct __siov *uio_iov; int uio_iovcnt; int uio_resid; };
struct __sbuf { unsigned char *_base; int _size; };
typedef struct {
    unsigned char *_p; int _r; int _w; u16 _flags; short _file; struct __sbuf _bf; int _lbfsize;
    void *_cookie; int (*_read)(void *, char *, int); int (*_write)(void *, const char *, int);
} SFILE;
#define __SLBF 0x0001   /* line buffered */
#define __SNBF 0x0002   /* unbuffered */
#define __SWR  0x0008   /* OK to write */
#define __SERR 0x0040
#define __SSTR 0x0200   /* string buffer */
#define BUFSIZ 1024
extern int sub_0801C170(SFILE *);                           /* __swsetup */
extern int sub_0801D070(SFILE *);                           /* fflush */
extern void *sub_0801DDDC(const void *, int, u32);          /* memchr */
extern void *sub_0801DE5C(void *, const void *, u32);       /* memmove */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define COPY(n) (void)sub_0801DE5C((void *)fp->_p, (void *)p, (u32)(n))
#define GETIOV(extra_work) \
    while (len == 0) { extra_work; p = iov->iov_base; len = iov->iov_len; iov++; }

/* newlib's __sfvwrite: writes a list of buffers to a stream according to its buffering mode. */
int sub_0801D4E0(fp, uio)
     register SFILE *fp;
     register struct __suio *uio;
{
    register u32 len;
    register const char *p;
    register struct __siov *iov;
    register int w, s;
    char *nl;
    int nlknown, nldist;

    if ((len = uio->uio_resid) == 0)
        return 0;
    {
        int t = __SWR;
        int e = fp->_flags;
        t &= e;
        if ((t == 0 || fp->_bf._base == 0) && sub_0801C170(fp))
            return -1;
    }
    /* FAKEMATCH: this is just iov = uio->uio_iov; len = 0; */
    {
        u32 zero = (u32)uio << 16;
        zero = (u16)zero;
        s = (int)uio;
        uio = (struct __suio *)((u32)uio + zero);
        s = *(int *)s;
    }
    iov = (struct __siov *)s;
    len = s << 16;
    len = (u16)len;
    if (fp->_flags & __SNBF) {
        do {
            GETIOV(;);
            w = (*fp->_write)(fp->_cookie, p, MIN(len, BUFSIZ));
            if (w <= 0)
                goto err;
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    } else if ((fp->_flags & __SLBF) == 0) {
        do {
            GETIOV(;);
            w = fp->_w;
            if (fp->_flags & __SSTR) {
                if (len < w)
                    w = len;
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
                w = len;
            } else if (fp->_p > fp->_bf._base && len > w) {
                COPY(w);
                fp->_p += w;
                if (sub_0801D070(fp))
                    goto err;
            } else if (len >= (w = fp->_bf._size)) {
                w = (*fp->_write)(fp->_cookie, p, w);
                if (w <= 0)
                    goto err;
            } else {
                w = len;
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    } else {
        nlknown = 0;
        do {
            GETIOV(nlknown = 0);
            if (!nlknown) {
                nl = sub_0801DDDC((void *)p, '\n', len);
                nldist = nl ? nl + 1 - p : len + 1;
                nlknown = 1;
            }
            s = MIN(len, nldist);
            w = fp->_w + fp->_bf._size;
            if (fp->_p > fp->_bf._base && s > w) {
                COPY(w);
                fp->_p += w;
                if (sub_0801D070(fp))
                    goto err;
            } else if (s >= (w = fp->_bf._size)) {
                w = (*fp->_write)(fp->_cookie, p, w);
                if (w <= 0)
                    goto err;
            } else {
                w = s;
                COPY(w);
                fp->_w -= w;
                fp->_p += w;
            }
            if ((nldist -= w) == 0) {
                if (sub_0801D070(fp))
                    goto err;
                nlknown = 0;
            }
            p += w;
            len -= w;
        } while ((uio->uio_resid -= w) != 0);
    }
    return 0;
err:
    {
        int t = __SERR;
        int e = fp->_flags;
        t |= e;
        fp->_flags = t;
    }
    return -1;
}
