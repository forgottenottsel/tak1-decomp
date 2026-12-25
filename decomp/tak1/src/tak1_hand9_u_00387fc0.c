/* Derived from newlib stdio vfprintf.c (vfprintf), reconstructed from the retail binary.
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

extern s32 av1_fn_00388090(s32 reent, void *fp, const char *fmt, void *ap); /* handles every conversion */
extern s32 av1_fn_00388ec0(s32 reent, void *fp, const char *fmt, void *ap); /* without the floating-point ones */

/* Prints through the smaller formatter unless the format has a floating-point conversion. */
s32 func_00387FC0(void *stream, const char *fmt, void *ap) {
    File *fp = (File *)stream;
    const char *p;

    for (p = fmt; *p; p++) {
        if (*p == '%' && p[1]) {
            p++;
            while (*p < 'A' && p[1]) p++; /* flags, width and precision */
            switch (*p) {
            case 'E':
            case 'G':
            case 'L': /* long double */
            case 'e':
            case 'f':
            case 'g':
                return av1_fn_00388090(fp->data, fp, fmt, ap);
            }
        }
    }
    return av1_fn_00388ec0(fp->data, fp, fmt, ap);
}
