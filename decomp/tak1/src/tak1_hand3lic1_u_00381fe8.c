/* Derived from newlib stdio printf.c (printf), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#if !defined(__mips__)
#include <stdarg.h>
#endif
extern u8 *av1_s9w17s4_g_003ea4dc[];
extern void av1_s9w17s4_fn_00387fc0(void *a0, const char *fmt, void *ap);
void av1_s9w17s4_00381fe8(const char *fmt, ...) {
#if defined(__mips__)
    register void *tmp;
    register u8 *next;
    void *ap;
    u8 *p;

    next = (u8 *)__builtin_next_arg(fmt);
    tmp = (void *)((__builtin_args_info(0) < 8)
        ? (next - ((8 - __builtin_args_info(0)) * 8))
        : next);
    ap = tmp;
    p = *av1_s9w17s4_g_003ea4dc;
    *(u8 **)(*(u8 **)(p + 8) + 0x54) = p;
    av1_s9w17s4_fn_00387fc0(*(void **)(p + 8), fmt, ap);
#else
    va_list ap;
    u8 *p;

    va_start(ap, fmt);
    p = *av1_s9w17s4_g_003ea4dc;
    *(u8 **)(*(u8 **)(p + 8) + 0x54) = p;
    av1_s9w17s4_fn_00387fc0(*(void **)(p + 8), fmt, &ap);
    va_end(ap);
#endif
}
