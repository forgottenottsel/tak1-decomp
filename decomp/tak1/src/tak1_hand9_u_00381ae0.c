/* Derived from newlib stdio fflush.c (fflush), reconstructed from the retail binary.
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

extern s32 av1_fn_00381ae0(void *stream); /* this function */

/* Writes out a stream's buffer; all streams' when the argument is null. */
s32 func_00381AE0(void *stream) {
    File *fp = (File *)stream;
    s32 p, n, t;

    if (fp == 0) return av1_fn_00381e80(PS2_PTR(av1_g_003ea4dc[0]), av1_fn_00381ae0);
    CHECK_INIT(fp);

    t = fp->flags;
    if ((t & SWR) == 0 || (p = fp->base) == 0) return 0;
    n = fp->p - p;

    fp->p = p;
    fp->w = t & (SLBF | SNBF) ? 0 : fp->size;

    while (n > 0) {
        t = PS2_CALLFN(s32, (s32, s32, s32), fp->write)(fp->cookie, p, n);
        if (t <= 0) {
            fp->flags |= SERR;
            return -1;
        }
        p += t;
        n -= t;
    }
    return 0;
}
