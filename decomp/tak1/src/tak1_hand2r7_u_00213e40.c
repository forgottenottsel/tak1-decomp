/* Derived from libgcc fp-bit.c (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 cls;
    u32 sign;
    s32 normal_exp;
    s32 pad0c;
    u64 frac;
    u64 pad18;
} FpNum;

extern void av1_fn_00213b08(void *src, FpNum *dst);
extern FpNum *av1_fn_00213ba8(FpNum *a, FpNum *b, FpNum *tmp);
extern u64 av1_fn_002139d8(FpNum *src);

u64 func_00213E40(u64 arg_a, u64 arg_b) {
    FpNum a;
    FpNum b;
    FpNum tmp;
    av1_fn_00213b08(&arg_a, &a);
    av1_fn_00213b08(&arg_b, &b);
    b.sign ^= 1;
    return av1_fn_002139d8(av1_fn_00213ba8(&a, &b, &tmp));
}
