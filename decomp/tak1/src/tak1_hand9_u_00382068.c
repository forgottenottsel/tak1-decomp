/* Derived from newlib stdio refill.c (__srefill), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A stdio stream; addresses are kept as words. */
typedef struct {
    s32 p;          /* 0x00: next byte in the buffer */
    s32 r;          /* 0x04: bytes left to read */
    s32 w;          /* 0x08: room left to write */
    s16 flags;      /* 0x0c */
    s16 file;
    s32 base;       /* 0x10: the buffer */
    s32 size;
    s32 lbfsize;    /* 0x18 */
    s32 cookie;     /* 0x1c: first argument of the four functions below */
    s32 read;
    s32 write;
    s32 seek;
    s32 close;
    s32 ub_base;    /* 0x30: buffer of ungetc, 0 when unused */
    s32 ub_size;
    s32 up;         /* 0x38: saved p and r while reading from it */
    s32 ur;
    u8 ubuf[3];
    u8 nbuf[1];
    s32 lb_base;
    s32 lb_size;
    s32 blksize;
    s32 offset;
    s32 data;       /* 0x54: library state this stream belongs to */
} File;

typedef struct {
    u8 pad00[0x38];
    s32 stdio_ready; /* 0x38 */
} Reent;

extern s32 av1_g_003ea4dc[]; /* address of the global library state */
extern void av1_fn_00381c50(void *reent); /* sets up the standard streams */

/* A stream made outside the library starts without its state. */
#define CHECK_INIT(fp)                                                                           \
    do {                                                                                         \
        if ((fp)->data == 0) (fp)->data = av1_g_003ea4dc[0];                                     \
        if (!((Reent *)PS2_PTR((fp)->data))->stdio_ready) av1_fn_00381c50(PS2_PTR((fp)->data));  \
    } while (0)

#define SLBF 0x0001
#define SNBF 0x0002
#define SRD 0x0004
#define SWR 0x0008
#define SRW 0x0010
#define SEOF 0x0020
#define SERR 0x0040
#define SMOD 0x2000

extern s32 av1_fn_00381e80(void *reent, s32 (*fn)(void *)); /* calls fn on every open stream */
extern s32 av1_fn_00381ae0(void *fp); /* fflush */
extern void av1_fn_00381f18(void *fp); /* gives the stream a buffer */
extern s32 av1_fn_00382048(void *fp); /* flushes a line-buffered output stream */

/* Refills an empty read buffer; -1 at the end of the file or on an error. */
s32 func_00382068(void *stream) {
    File *fp = (File *)stream;

    CHECK_INIT(fp);
    fp->r = 0;
    if (fp->flags & SEOF) return -1;

    if ((fp->flags & SRD) == 0) {
        if ((fp->flags & SRW) == 0) return -1;
        if (fp->flags & SWR) { /* switch to reading */
            if (av1_fn_00381ae0(fp)) return -1;
            fp->flags &= ~SWR;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= SRD;
    } else if (fp->ub_base != 0) {
        /* The ungetc buffer is used up: go back to the real one. */
        if ((fp->r = fp->ur) != 0) {
            fp->p = fp->up;
            return 0;
        }
    }

    if (fp->base == 0) av1_fn_00381f18(fp);
    if (fp->flags & (SLBF | SNBF)) av1_fn_00381e80(PS2_PTR(fp->data), av1_fn_00382048);
    fp->p = fp->base;
    fp->r = PS2_CALLFN(s32, (s32, s32, s32), fp->read)(fp->cookie, fp->p, fp->size);
    fp->flags &= ~SMOD;
    if (fp->r <= 0) {
        if (fp->r == 0) {
            fp->flags |= SEOF;
        } else {
            fp->r = 0;
            fp->flags |= SERR;
        }
        return -1;
    }
    return 0;
}
