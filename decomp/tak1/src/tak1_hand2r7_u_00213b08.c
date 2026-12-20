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

void func_00213B08(const u64 *src, FpNum *dst) {
    u64 fraction;
    s32 exp;
    s32 sign;
    fraction = *src & ((1ULL << 52) - 1ULL);
    exp = ((s32)(*src >> 52)) & 0x7ff;
    sign = ((s32)(*src >> 63)) & 1;
    dst->sign = sign;
    if (exp == 0) {
        if (fraction == 0 || 1) {
            dst->cls = 2;
        } else {
            dst->normal_exp = exp - 1023 + 1;
            fraction <<= 8;
            dst->cls = 3;
            while (fraction < (1ULL << 60)) {
                fraction <<= 1;
                dst->normal_exp--;
            }
            dst->frac = fraction;
        }
    } else if (exp == 0x7ff) {
        if (fraction == 0) {
            dst->cls = 4;
        } else {
            if (fraction & 0x8000000000000ULL) {
                dst->cls = 1;
            } else {
                dst->cls = 0;
            }
            dst->frac = fraction;
        }
    } else {
        dst->normal_exp = exp - 1023;
        dst->cls = 3;
        dst->frac = (fraction << 8) | (1ULL << 60);
    }
}
