/* Derived from newlib stdio fread.c (fread), reconstructed from the retail binary.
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

extern void av1_fn_00381d20(void *dst, const void *src, u32 n);
extern s32 av1_fn_00382068(void *fp); /* refills the buffer, nonzero at the end of the file or on an error */

/* Reads count items of size bytes; returns how many were read. */
u32 func_00381D58(void *buf, u32 size, u32 count, void *stream) {
    File *fp = (File *)stream;
    u32 resid;
    u8 *p;
    s32 r;
    u32 total;

    if ((resid = count * size) == 0) return 0;
    if (fp->r < 0) fp->r = 0;
    total = resid;
    p = (u8 *)buf;
    while (resid > (u32)(r = fp->r)) {
        av1_fn_00381d20(p, PS2_PTR(fp->p), (u32)r);
        fp->p += r;
        p += r;
        resid -= (u32)r;
        if (av1_fn_00382068(fp)) return (total - resid) / size;
    }
    av1_fn_00381d20(p, PS2_PTR(fp->p), resid);
    fp->r -= (s32)resid;
    fp->p += (s32)resid;
    return count;
}
