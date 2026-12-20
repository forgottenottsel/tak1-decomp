/* Derived from libgcc fp-bit.c (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u32 cls;
    u32 sign;
    s32 normal_exp;
    u32 frac;
} FpNumF_212610;

typedef union {
    u32 value_raw;
#if defined(__mips__)
    struct {
        u32 fraction : 23;
        u32 exp : 8;
        u32 sign : 1;
    } bits;
#endif
} FloUF_212610;

void func_00212610(void *src_p, void *dst_p) {
    FloUF_212610 *src = (FloUF_212610 *)src_p;
    FpNumF_212610 *dst = (FpNumF_212610 *)dst_p;
    u32 fraction;
    s32 exp;
    s32 sign;
#if defined(__mips__)
    fraction = src->bits.fraction;
    exp = src->bits.exp;
    sign = src->bits.sign;
#else
    fraction = src->value_raw & ((1U << 23) - 1U);
    exp = (s32)((src->value_raw >> 23) & 0xff);
    sign = (s32)(src->value_raw >> 31);
#endif
    dst->sign = sign;
    if (exp == 0) {
        if (fraction == 0 || 1) {
            dst->cls = 2;
        } else {
            dst->normal_exp = exp - 127 + 1;
            fraction <<= 7;
            dst->cls = 3;
            while (fraction < (1U << 30)) {
                fraction <<= 1;
                dst->normal_exp--;
            }
            dst->frac = fraction;
        }
    } else if (exp == 0xff) {
        if (fraction == 0) {
            dst->cls = 4;
        } else {
            if (fraction & 0x100000U) {
                dst->cls = 1;
            } else {
                dst->cls = 0;
            }
            dst->frac = fraction;
        }
    } else {
        dst->normal_exp = exp - 127;
        dst->cls = 3;
        dst->frac = (fraction << 7) | (1U << 30);
    }
}
