/* Derived from libgcc libgcc2.c (__fixdfdi) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <stdint.h>
#endif
extern f64 av1_s6sdk_00214420(s32 a);
extern f64 av1_s6sdk_00213ea8(f64 a, f64 b);
extern f64 av1_s6sdk_00213de8(f64 a, f64 b);
extern s32 av1_s6sdk_002143d0(f64 a, f64 b);
extern f64 av1_s6sdk_00213e40(f64 a, f64 b);
extern s32 av1_s6sdk_00214570(f64 x);
extern u64 av1_sdk_00391448(f64 a);
extern f64 av1_sdk_00391630(s64 u);
#undef AV1_S6SDK_KERNEL_GUARD
s64 av1_sdk_003913a8(f64 x) {
    if (av1_s6sdk_002143d0(x, 0.0) < 0) {
        return -(s64)av1_sdk_00391448(av1_s6sdk_00213e40(0.0, x));
    }
    return (s64)av1_sdk_00391448(x);
}
f64 av1_sdk_00391630(s64 u) {
    f64 d = av1_s6sdk_00214420((s32)(u >> 32));
    s32 lo;
    f64 flo;
    d = av1_s6sdk_00213ea8(d, 65536.0);
    d = av1_s6sdk_00213ea8(d, 65536.0);
    lo = (s32)(u & 0xffffffffU);
    flo = av1_s6sdk_00214420(lo);
    if (lo < 0) {
        flo = av1_s6sdk_00213de8(flo, 4294967296.0);
    }
    return av1_s6sdk_00213de8(d, flo);
}
u64 av1_sdk_00391448(f64 a) {
    f64 v;
    s64 acc;
    f64 f;
    u32 lo;
    if (av1_s6sdk_002143d0(a, 0.0) < 0) {
        return 0ULL;
    }
    v = av1_s6sdk_00213ea8(a, 1.0 / 4294967296.0);
    acc = (s64)av1_s6sdk_00214570(v) << 32;
    if (acc >= 0) {
        f = av1_sdk_00391630(acc);
    } else {
        u64 u = (u64)acc;
        f = av1_sdk_00391630((s64)((u & 1ULL) | (u >> 1)));
        f = av1_s6sdk_00213de8(f, f);
    }
    a = av1_s6sdk_00213e40(a, f);
    if (av1_s6sdk_002143d0(a, 0.0) < 0) {
        lo = (u32)av1_s6sdk_00214570(av1_s6sdk_00213e40(0.0, a));
        acc -= (s64)(u64)lo;
    } else {
        lo = (u32)av1_s6sdk_00214570(a);
        acc += (s64)(u64)lo;
    }
    return (u64)acc;
}
