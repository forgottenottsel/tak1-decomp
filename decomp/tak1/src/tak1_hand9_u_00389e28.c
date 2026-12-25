/* Derived from newlib stdio ungetc.c (ungetc), reconstructed from the retail binary.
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

#define SRD 0x0004
#define SWR 0x0008
#define SRW 0x0010
#define SEOF 0x0020

extern s32 av1_fn_00381ae0(void *stream);                 /* fflush */
extern s32 av1_fn_0038ba28(s32 fd, const void *p, s32 n); /* write */
extern const char av1_g_0041f4d0[];

/* This build cannot grow the pushback buffer: it reports the problem on standard output. */
static __inline__ s32 grow_pushback(File *fp) {
    (void)fp;
    av1_fn_0038ba28(1, av1_g_0041f4d0, 0x44);
    return -1;
}

/* Puts a byte back at the front of a stream. */
s32 func_00389E28(s32 c, void *stream) {
    File *fp = (File *)stream;

    if (c == -1) return -1;
    CHECK_INIT(fp);
    fp->flags &= ~SEOF;
    if ((fp->flags & SRD) == 0) { /* switch to reading */
        if ((fp->flags & SRW) == 0) return -1;
        if (fp->flags & SWR) {
            if (av1_fn_00381ae0(fp)) return -1;
            fp->flags &= ~SWR;
            fp->w = 0;
            fp->lbfsize = 0;
        }
        fp->flags |= SRD;
    }
    c = (u8)c;

    if (fp->ub_base != 0) { /* already reading pushed-back bytes */
        if (fp->r >= fp->ub_size && grow_pushback(fp)) return -1;
        *(u8 *)PS2_PTR(--fp->p) = (u8)c;
        fp->r++;
        return c;
    }

    /* The byte that was just read: step back over it. */
    if (fp->base != 0 && (u32)fp->p > (u32)fp->base && ((u8 *)PS2_PTR(fp->p))[-1] == c) {
        fp->p--;
        fp->r++;
        return c;
    }

    fp->ur = fp->r;
    fp->up = fp->p;
    fp->ub_base = PS2_ADDR(fp->ubuf);
    fp->ub_size = sizeof(fp->ubuf);
    fp->ubuf[sizeof(fp->ubuf) - 1] = (u8)c;
    fp->p = PS2_ADDR(&fp->ubuf[sizeof(fp->ubuf) - 1]);
    fp->r = 1;
    return c;
}
