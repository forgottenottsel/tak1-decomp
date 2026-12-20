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

s32 func_002142B8(FpNum *a, FpNum *b) {
    if (isnan_fp(a) || isnan_fp(b)) {
        return 1;
    }
    if (isinf_fp(a) && isinf_fp(b)) {
        return (s32)(b->sign - a->sign);
    }
    if (isinf_fp(a)) {
        return a->sign ? -1 : 1;
    }
    if (isinf_fp(b)) {
        return b->sign ? 1 : -1;
    }
    if (iszero_fp(a) && iszero_fp(b)) {
        return 0;
    }
    if (iszero_fp(a)) {
        return b->sign ? 1 : -1;
    }
    if (iszero_fp(b)) {
        return a->sign ? -1 : 1;
    }
    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }
    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }
    if (a->frac > b->frac) {
        return a->sign ? -1 : 1;
    }
    if (a->frac < b->frac) {
        return a->sign ? 1 : -1;
    }
    return 0;
}
