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

extern void av1_fn_00213b08(void *src, FpNum *dst);
static __inline__ s32 iszero_fp(FpNum *x) { return x->cls == 2; }
static __inline__ s32 isnan_fp(FpNum *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_fp(FpNum *x) { return x->cls == 4; }

u32 func_00214570(u64 arg_a) {
    FpNum a;
    av1_fn_00213b08(&arg_a, &a);
    if (iszero_fp(&a)) {
        return 0;
    }
    if (isnan_fp(&a)) {
        return 0;
    }
    if (a.sign) {
        return 0;
    }
    if (isinf_fp(&a)) {
        return 0xffffffffU;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    if (a.normal_exp > 31) {
        return 0xffffffffU;
    } else if (a.normal_exp > 60) {
        return (u32)(a.frac << (a.normal_exp - 60));
    } else {
        return (u32)(a.frac >> (60 - a.normal_exp));
    }
}
