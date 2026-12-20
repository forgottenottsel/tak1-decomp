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
} FpNumF_212798;

extern void av1_fn_00212610(void *src, void *dst);
extern u64 av1_fn_00214610(u32 cls, u32 sign, s32 exp, u64 frac);

u64 func_00212798(f32 arg_a) {
    FpNumF_212798 in;
    av1_fn_00212610(&arg_a, &in);
    return av1_fn_00214610(in.cls, in.sign, in.normal_exp, ((u64)in.frac) << 30);
}
