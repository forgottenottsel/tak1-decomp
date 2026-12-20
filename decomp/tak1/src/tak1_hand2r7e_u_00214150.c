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
} FpNum_214150;

extern void av1_fn_00213b08(void *src, void *dst);
extern u64 av1_fn_002139d8(void *src);
extern u8 av1_g_004352b0[];

static __inline__ s32 iszero_fp_214150(FpNum_214150 *x) { return x->cls == 2; }
static __inline__ s32 isnan_fp_214150(FpNum_214150 *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_fp_214150(FpNum_214150 *x) { return x->cls == 4; }

static __inline__ FpNum_214150 *fpdiv_parts_214150(FpNum_214150 *a, FpNum_214150 *b) {
    u64 bit;
    u64 numerator;
    u64 denominator;
    u64 quotient;

    if (isnan_fp_214150(a)) {
        return a;
    }
    if (isnan_fp_214150(b)) {
        return b;
    }
    a->sign = a->sign ^ b->sign;
    if (isinf_fp_214150(a) || iszero_fp_214150(a)) {
        if (a->cls == b->cls) {
            return (FpNum_214150 *)(void *)av1_g_004352b0;
        }
        return a;
    }
    if (isinf_fp_214150(b)) {
        a->frac = 0;
        a->normal_exp = 0;
        return a;
    }
    if (iszero_fp_214150(b)) {
        a->cls = 4;
        return a;
    }
    {
        a->normal_exp = a->normal_exp - b->normal_exp;
        numerator = a->frac;
        denominator = b->frac;
        if (numerator < denominator) {
            numerator *= 2;
            a->normal_exp--;
        }
        bit = 1ULL << 60;
        quotient = 0;
        while (bit) {
            if (numerator >= denominator) {
                quotient |= bit;
                numerator -= denominator;
            }
            bit >>= 1;
            numerator *= 2;
        }
        if ((quotient & 0xff) == 0x80) {
            if (quotient & (1 << 8)) {
                quotient += 0x7f + 1;
            } else if (numerator) {
                quotient += 0x7f + 1;
            }
        }
        a->frac = quotient;
        return a;
    }
}

u64 func_00214150(u64 arg_a, u64 arg_b) {
    FpNum_214150 a;
    FpNum_214150 b;
    FpNum_214150 *res;
    av1_fn_00213b08(&arg_a, &a);
    av1_fn_00213b08(&arg_b, &b);
    res = fpdiv_parts_214150(&a, &b);
    return av1_fn_002139d8(res);
}
