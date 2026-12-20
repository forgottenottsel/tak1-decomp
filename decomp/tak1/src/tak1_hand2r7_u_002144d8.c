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
extern FpNum *av1_fn_00213ba8(FpNum *a, FpNum *b, FpNum *tmp);
extern u64 av1_fn_002139d8(FpNum *src);

static __inline__ s32 iszero_2144d8(FpNum *x) { return x->cls == 2; }
static __inline__ s32 isnan_2144d8(FpNum *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_2144d8(FpNum *x) { return x->cls == 4; }

s32 func_002144D8(u64 arg_a) {
    FpNum a;
    s32 tmp;
    av1_fn_00213b08(&arg_a, &a);
    if (iszero_2144d8(&a)) {
        return 0;
    }
    if (isnan_2144d8(&a)) {
        return 0;
    }
    if (isinf_2144d8(&a)) {
        return a.sign ? (-0x7fffffff) - 1 : 0x7fffffff;
    }
    if (a.normal_exp < 0) {
        return 0;
    }
    if (a.normal_exp > 30) {
        return a.sign ? (-0x7fffffff) - 1 : 0x7fffffff;
    }
    tmp = (s32)(a.frac >> (60 - a.normal_exp));
    return a.sign ? (-tmp) : (tmp);
}
