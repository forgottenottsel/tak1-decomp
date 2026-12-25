#include "ps2_vu0_mmi.h"

/* Derived from libgcc fp-bit.c (dpmul, _fpmul_parts) (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"

/* An unpacked double. */
typedef enum { CLASS_SNAN, CLASS_QNAN, CLASS_ZERO, CLASS_NUMBER, CLASS_INFINITY } FpClass;
typedef struct {
    FpClass cls;
    u32 sign;
    s32 normal_exp;
    union {
        u64 ll;
        u32 l[2];
    } fraction;
} FpNum;

#define LOW_WORD 0xffffffffU
#define HIGH_WORD 0xffffffff00000000ULL
#define TOP_BIT 0x8000000000000000ULL
#define IMPLICIT_1 (1ULL << 60) /* the leading one of a normalised fraction */
#define IMPLICIT_2 (1ULL << 61)
/* The low 8 bits of a fraction are guard bits, used only to round. */
#define GUARD_BITS 8
#define GUARD_MASK 0xff
#define GUARD_HALF 0x80
#define GUARD_ROUND 0x7f

/* unpack */
extern void av1_fn_00213b08(const u64 *src, void *dst);
/* pack */
extern u64 av1_fn_002139d8(const void *src);
/* 64-bit product (__muldi3) */
extern u64 av1_fn_00217278(u64 a, u64 b) __attribute__((const));
/* the not-a-number result */
extern u8 av1_g_004352b0[];

static __inline__ s32 is_zero(const FpNum *x) { return x->cls == CLASS_ZERO; }
static __inline__ s32 is_nan(const FpNum *x) { return x->cls == CLASS_SNAN || x->cls == CLASS_QNAN; }
static __inline__ s32 is_inf(const FpNum *x) { return x->cls == CLASS_INFINITY; }

/* a * b; the result is a, b, the not-a-number value or tmp. */
static __inline__ FpNum *multiply_parts(FpNum *a, FpNum *b, FpNum *tmp) {
    u64 low = 0;
    u64 high = 0;

    if (is_nan(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (is_nan(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (is_inf(a)) {
        if (is_zero(b)) {
            return (FpNum *)(void *)av1_g_004352b0;
        }
        a->sign = a->sign != b->sign;
        return a;
    }
    if (is_inf(b)) {
        if (is_zero(a)) {
            return (FpNum *)(void *)av1_g_004352b0;
        }
        b->sign = a->sign != b->sign;
        return b;
    }
    if (is_zero(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (is_zero(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    {
        /* The 128-bit product from four 64-bit ones. */
        u64 a_low = a->fraction.ll & LOW_WORD;
        u64 a_high = a->fraction.ll >> 32;
        u64 b_low = b->fraction.ll & LOW_WORD;
        u64 b_high = b->fraction.ll >> 32;
        u64 low_low = av1_fn_00217278(b_low, a_low);
        u64 high_low = av1_fn_00217278(b_high, a_low);
        u64 low_high = av1_fn_00217278(b_low, a_high);
        u64 high_high = av1_fn_00217278(b_high, a_high);
        u64 middle = high_low + low_high;
        u64 shifted;
        u64 result_high = 0;
        u64 result_low = 0;

        if (middle < high_low) {
            result_high += 0x100000000ULL;
        }
        shifted = (middle << 32) & HIGH_WORD;
        result_low = low_low + shifted;
        if (result_low < low_low) {
            result_high++;
        }
        result_high += ((middle >> 32) & LOW_WORD) + high_high;
        high = result_high;
        low = result_low;
    }
    tmp->normal_exp = a->normal_exp + b->normal_exp;
    tmp->sign = a->sign != b->sign;
    tmp->normal_exp += 4;
    while (high >= IMPLICIT_2) {
        tmp->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= TOP_BIT;
        }
        high >>= 1;
    }
    while (high < IMPLICIT_1) {
        tmp->normal_exp--;
        high <<= 1;
        if (low & TOP_BIT) {
            high |= 1;
        }
        low <<= 1;
    }
    /* Halfway: round to even. */
    if ((high & GUARD_MASK) == GUARD_HALF) {
        if (high & (1 << GUARD_BITS)) {
            high += GUARD_ROUND + 1;
        } else if (low) {
            high += GUARD_ROUND + 1;
        }
    }
    tmp->fraction.ll = high;
    tmp->cls = CLASS_NUMBER;
    return tmp;
}

/* The product of two doubles, given and returned as bits. */
u64 func_00213EA8(u64 arg_a, u64 arg_b) {
    FpNum a;
    FpNum b;
    FpNum tmp;

    av1_fn_00213b08(&arg_a, &a);
    av1_fn_00213b08(&arg_b, &b);
    return av1_fn_002139d8(multiply_parts(&a, &b, &tmp));
}
