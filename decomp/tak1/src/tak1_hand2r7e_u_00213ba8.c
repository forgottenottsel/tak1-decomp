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
} FpNum_213ba8;

extern u8 av1_g_004352b0[];

static __inline__ s32 iszero_fp_213ba8(FpNum_213ba8 *x) { return x->cls == 2; }
static __inline__ s32 isnan_fp_213ba8(FpNum_213ba8 *x) { return x->cls == 0 || x->cls == 1; }
static __inline__ s32 isinf_fp_213ba8(FpNum_213ba8 *x) { return x->cls == 4; }

void *func_00213BA8(void *a_p, void *b_p, void *tmp_p) {
    FpNum_213ba8 *a = (FpNum_213ba8 *)a_p;
    FpNum_213ba8 *b = (FpNum_213ba8 *)b_p;
    FpNum_213ba8 *tmp = (FpNum_213ba8 *)tmp_p;
    s64 tfraction;
    s32 a_normal_exp;
    s32 b_normal_exp;
    u64 a_fraction;
    u64 b_fraction;

    if (isnan_fp_213ba8(a)) {
        return a;
    }
    if (isnan_fp_213ba8(b)) {
        return b;
    }
    if (isinf_fp_213ba8(a)) {
        if (isinf_fp_213ba8(b) && a->sign != b->sign) {
            return (FpNum_213ba8 *)(void *)av1_g_004352b0;
        }
        return a;
    }
    if (isinf_fp_213ba8(b)) {
        return b;
    }
    if (iszero_fp_213ba8(b)) {
        if (iszero_fp_213ba8(a)) {
            *tmp = *a;
            tmp->sign = a->sign & b->sign;
            return tmp;
        }
        return a;
    }
    if (iszero_fp_213ba8(a)) {
        return b;
    }
    {
        s32 diff;
        a_normal_exp = a->normal_exp;
        b_normal_exp = b->normal_exp;
        a_fraction = a->frac;
        b_fraction = b->frac;
        diff = a_normal_exp - b_normal_exp;
        if (diff < 0) {
            diff = -diff;
        }
        if (diff < 64) {
            while (a_normal_exp > b_normal_exp) {
                b_normal_exp++;
                b_fraction = (b_fraction & 1) | (b_fraction >> 1);
            }
            while (b_normal_exp > a_normal_exp) {
                a_normal_exp++;
                a_fraction = (a_fraction & 1) | (a_fraction >> 1);
            }
        } else {
            if (a_normal_exp > b_normal_exp) {
                b_normal_exp = a_normal_exp;
                b_fraction = 0;
            } else {
                a_normal_exp = b_normal_exp;
                a_fraction = 0;
            }
        }
    }
    if (a->sign != b->sign) {
        if (a->sign) {
            tfraction = -(s64)a_fraction + (s64)b_fraction;
        } else {
            tfraction = (s64)a_fraction - (s64)b_fraction;
        }
        if (tfraction >= 0) {
            tmp->sign = 0;
            tmp->normal_exp = a_normal_exp;
            tmp->frac = (u64)tfraction;
        } else {
            tmp->sign = 1;
            tmp->normal_exp = a_normal_exp;
            tmp->frac = (u64)-tfraction;
        }
        while (tmp->frac < (1ULL << 60) && tmp->frac) {
            tmp->frac <<= 1;
            tmp->normal_exp--;
        }
    } else {
        tmp->sign = a->sign;
        tmp->normal_exp = a_normal_exp;
        tmp->frac = a_fraction + b_fraction;
    }
    tmp->cls = 3;
    if (tmp->frac >= (1ULL << 61)) {
        tmp->frac = (tmp->frac & 1) | (tmp->frac >> 1);
        tmp->normal_exp++;
    }
    return tmp;
}
