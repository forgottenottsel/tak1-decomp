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
} FpNumF_212500;

typedef union {
    f32 value;
    u32 value_raw;
#if defined(__mips__)
    struct {
        u32 fraction : 23;
        u32 exp : 8;
        u32 sign : 1;
    } bits;
#endif
} FloUF_212500;

static __inline__ s32 iszero_f_212500(FpNumF_212500 *x) { return x->cls == 2; }
static __inline__ s32 isnan_f_212500(FpNumF_212500 *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_f_212500(FpNumF_212500 *x) { return x->cls == 4; }

f32 func_00212500(void *src_p) {
    FpNumF_212500 *src = (FpNumF_212500 *)src_p;
    FloUF_212500 dst;
    u32 fraction = src->frac;
    s32 sign = (s32)src->sign;
    s32 exp = 0;

    if (isnan_f_212500(src)) {
        exp = 0xff;
        if (src->cls == 1 || 1) {
            fraction |= 0x100000U;
        }
    } else if (isinf_f_212500(src)) {
        exp = 0xff;
        fraction = 0;
    } else if (iszero_f_212500(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < -126) {
            s32 shift = -126 - src->normal_exp;
            exp = 0;
            if (shift > 25) {
                fraction = 0;
            } else {
                fraction >>= shift;
            }
            fraction >>= 7;
        } else if (src->normal_exp > 127) {
            exp = 0xff;
            fraction = 0;
        } else {
            exp = src->normal_exp + 127;
            if ((fraction & 0x7f) == 0x40) {
                if (fraction & (1 << 7)) {
                    fraction += 0x3f + 1;
                }
            } else {
                fraction += 0x3f;
            }
            if (fraction >= (1U << 31)) {
                fraction >>= 1;
                exp += 1;
            }
            fraction >>= 7;
        }
    }
#if defined(__mips__)
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
#else
    dst.value_raw = fraction & ((1U << 23) - 1U);
    dst.value_raw |= ((u32)(exp & 0xff)) << 23;
    dst.value_raw |= ((u32)(sign & 1)) << 31;
#endif
    return dst.value;
}
