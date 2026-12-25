/* Derived from newlib stdio vsprintf.c (vsprintf), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_s9w17s1_g_003ea4dc;
extern s32 av1_s9w17s1_fn_00387fc0(void *a0, const s8 *fmt, void *ap);
s32 av1_s9w17s1_00383070(s8 *str, const s8 *fmt, void *ap) {
    struct {
        s32 p; /* s8 * */
        s32 r;
        s32 w;
        s16 flags;
        s16 file;
        s32 bf_base; /* s8 * */
        s32 bf_size;
        u8 pad[0x3c];
        s32 data;
    } f;
    s32 ret;

    f.flags = 0x208;
    f.p = PS2_ADDR(str);
    f.bf_base = PS2_ADDR(str);
    f.w = 0x7FFFFFFF;
    f.bf_size = 0x7FFFFFFF;
    f.data = av1_s9w17s1_g_003ea4dc;
    ret = av1_s9w17s1_fn_00387fc0(&f, fmt, ap);
    *((s8 *)PS2_PTR(f.p)) = 0;
    return ret;
}
