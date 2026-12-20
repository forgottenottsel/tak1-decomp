/* Derived from libgcc libgcc2.c (__fixunssfdi) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f64 av1_fn_00212798(f32 a);
extern s32 av1_fn_002143d0(f64 a, f64 b);
extern f64 av1_fn_00213ea8(f64 a, f64 b);
extern s32 av1_fn_00214570(f64 x);
extern f64 av1_fn_00391630(s64 u);
extern f64 av1_fn_00213de8(f64 a, f64 b);
extern f64 av1_fn_00213e40(f64 a, f64 b);

u64 func_00391538(f32 fa) {
    f64 a;
    f64 v;
    s64 acc;
    f64 f;
    u32 lo;
    a = av1_fn_00212798(fa);
    if (av1_fn_002143d0(a, 0.0) < 0) {
        return 0ULL;
    }
    v = av1_fn_00213ea8(a, 1.0 / 4294967296.0);
    acc = (s64)av1_fn_00214570(v) << 32;
    if (acc >= 0) {
        f = av1_fn_00391630(acc);
    } else {
        u64 u = (u64)acc;
        f = av1_fn_00391630((s64)((u & 1ULL) | (u >> 1)));
        f = av1_fn_00213de8(f, f);
    }
    a = av1_fn_00213e40(a, f);
    if (av1_fn_002143d0(a, 0.0) < 0) {
        lo = (u32)av1_fn_00214570(av1_fn_00213e40(0.0, a));
        acc -= (s64)(u64)lo;
    } else {
        lo = (u32)av1_fn_00214570(a);
        acc += (s64)(u64)lo;
    }
    return (u64)acc;
}
