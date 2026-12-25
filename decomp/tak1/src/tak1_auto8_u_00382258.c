/* Derived from newlib stdio sscanf.c (sscanf), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif
extern s32 av1_g_003ea4dc[];
extern u8 av1_g_00382250[];
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_00382460(void *fp, const char *fmt, void *ap);
typedef struct {
    s32 p; /* u8 * */
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    s32 base; /* u8 * */
    s32 size;
    s32 lbfsize;
    s32 cookie;
    s32 read;
    s32 write;
    s32 seek;
    s32 close;
    s32 ub_base; /* u8 * */
    s32 ub_size;
    s32 up; /* u8 * */
    s32 ur;
    u8 ubuf[3];
    u8 nbuf[1];
    s32 lb_base; /* u8 * */
    s32 lb_size;
    s32 blksize;
    s32 offset;
    s32 data;
} sfile_t;
s32 func_00382258(const char *str, const char *fmt, ...)
{
    s32 ret;
    sfile_t f;
#if defined(__mips__)
    register void *tmp;
    register u8 *next;
    void *ap;
#else
    va_list ap;
#endif
    f.flags = 4;
    f.base = f.p = PS2_ADDR((u8 *)str);
    f.size = f.r = av1_fn_00381438(str);
    f.read = PS2_ADDR(av1_g_00382250);
    f.ub_base = 0;
    f.lb_base = 0;
    f.data = av1_g_003ea4dc[0];
#if defined(__mips__)
    next = (u8 *)__builtin_next_arg(fmt);
    tmp = (void *)((__builtin_args_info(2) < 8)
        ? (next - ((8 - __builtin_args_info(2)) * 8))
        : next);
    ap = tmp;
    ret = av1_fn_00382460(&f, fmt, ap);
#else
    va_start(ap, fmt);
    ret = av1_fn_00382460(&f, fmt, &ap);
    va_end(ap);
#endif
    return ret;
}
