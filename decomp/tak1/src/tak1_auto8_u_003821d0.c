/* Derived from newlib stdio sprintf.c (sprintf), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif
extern s32 av1_g_003ea4dc[];
extern s32 av1_fn_00387fc0(void *a0, const char *fmt, void *ap);
typedef struct {
    u8 *p;
    s32 r;
    s32 w;
    s16 flags;
    s16 file;
    u8 *base;
    s32 size;
    u8 pad[0x3c];
    s32 data;
} sfile_t;
s32 func_003821D0(char *str, const char *fmt, ...)
{
    s32 ret;
    sfile_t f;
#if defined(__mips__)
    register void *tmp;
    register u8 *next;
    void *ap;

    f.flags = 0x208;
    f.base = f.p = (u8 *)str;
    f.size = f.w = 0x7fffffff;
    f.data = av1_g_003ea4dc[0];
    next = (u8 *)__builtin_next_arg(fmt);
    tmp = (void *)((__builtin_args_info(2) < 8)
        ? (next - ((8 - __builtin_args_info(2)) * 8))
        : next);
    ap = tmp;
    ret = av1_fn_00387fc0(&f, fmt, ap);
#else
    va_list ap;

    f.flags = 0x208;
    f.base = f.p = (u8 *)str;
    f.size = f.w = 0x7fffffff;
    f.data = av1_g_003ea4dc[0];
    va_start(ap, fmt);
    ret = av1_fn_00387fc0(&f, fmt, &ap);
    va_end(ap);
#endif
    *f.p = 0;
    return ret;
}
