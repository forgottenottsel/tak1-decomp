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
    s32 pad0c;
    u64 frac;
    u64 pad18;
} FpNum;

static __inline__ s32 iszero_fp(FpNum *x) { return x->cls == 2; }
static __inline__ s32 isnan_fp(FpNum *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_fp(FpNum *x) { return x->cls == 4; }

typedef union {
    u64 value_raw;
#if defined(__mips__)
    struct {
        u64 fraction : 52;
        u32 exp : 11;
        u32 sign : 1;
    } bits;
#endif
} FloU_2139d8;

u64 func_002139D8(FpNum *src) {
    FloU_2139d8 dst;
    u64 fraction = src->frac;
    s32 sign = (s32)src->sign;
    s32 exp = 0;

    if (isnan_fp(src)) {
        exp = 0x7ff;
        if (src->cls == 1 || 1) {
            fraction |= 0x8000000000000ULL;
        }
    } else if (isinf_fp(src)) {
        exp = 0x7ff;
        fraction = 0;
    } else if (iszero_fp(src)) {
        exp = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exp = 0;
    } else {
        if (src->normal_exp < -1022) {
            s32 shift = -1022 - src->normal_exp;
            exp = 0;
            if (shift > 56) {
                fraction = 0;
            } else {
                fraction >>= shift;
            }
            fraction >>= 8;
        } else if (src->normal_exp > 1023) {
            exp = 0x7ff;
            fraction = 0;
        } else {
            exp = src->normal_exp + 1023;
            if ((fraction & 0xff) == 0x80) {
                if (fraction & (1 << 8)) {
                    fraction += 0x7f + 1;
                }
            } else {
                fraction += 0x7f;
            }
            if (fraction >= (1ULL << 61)) {
                fraction >>= 1;
                exp += 1;
            }
            fraction >>= 8;
        }
    }
#if defined(__mips__)
    dst.bits.fraction = fraction;
    dst.bits.exp = exp;
    dst.bits.sign = sign;
#else
    dst.value_raw = fraction & ((1ULL << 52) - 1ULL);
    dst.value_raw |= ((u64)(exp & 0x7ff)) << 52;
    dst.value_raw |= ((u64)(sign & 1)) << 63;
#endif
    return dst.value_raw;
}
