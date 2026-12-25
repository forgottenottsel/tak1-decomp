#include "ps2_vu0_mmi.h"

/* Derived from newlib libm s_floor.c (floor) (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

typedef union {
    f64 value;
    struct {
        u32 low;
        u32 high;
    } parts;
} DoubleShape;

#define EXTRACT_WORDS(hi, lo, d)       \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        (hi) = (s32)shape.parts.high;  \
        (lo) = shape.parts.low;   \
    } while (0)
#define INSERT_WORDS(d, hi, lo)        \
    do {                               \
        DoubleShape shape;             \
        shape.parts.high = (u32)(hi);  \
        shape.parts.low = (u32)(lo);   \
        (d) = shape.value;             \
    } while (0)

/* The FPU is single precision only: double arithmetic is done by library calls. */
#define ADD av1_fn_00213de8
extern f64 ADD(f64 a, f64 b); /* a + b */
#define COMPARE av1_fn_002143d0
extern s32 COMPARE(f64 a, f64 b); /* negative, 0 or positive as a < b, a == b or a > b */

extern const f64 av1_g_0041ef38; /* 1e300: adding it marks the result as inexact */
#define HUGE av1_g_0041ef38

/* Rounds down to an integer, by clearing the fraction bits. */
f64 func_00386948(f64 x) {
    s32 i0, i1, j0;
    u32 i, j;

    EXTRACT_WORDS(i0, i1, x);
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) { /* |x| < 1 */
            if (COMPARE(ADD(x, HUGE), 0.0) > 0) {
                if (i0 >= 0) {
                    i0 = i1 = 0;
                } else if (((i0 & 0x7fffffff) | i1) != 0) {
                    i0 = (s32)0xbff00000; /* -1 */
                    i1 = 0;
                }
            }
        } else {
            i = 0x000fffff >> j0;
            if ((((u32)i0 & i) | (u32)i1) == 0) return x; /* already an integer */
            if (COMPARE(ADD(x, HUGE), 0.0) > 0) {
                if (i0 < 0) i0 += 0x00100000 >> j0;
                i0 &= (s32)~i;
                i1 = 0;
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return ADD(x, x); /* infinity or NaN */
        return x;
    } else {
        i = 0xffffffffU >> (j0 - 20);
        if (((u32)i1 & i) == 0) return x;
        if (COMPARE(ADD(x, HUGE), 0.0) > 0) {
            if (i0 < 0) {
                if (j0 == 20) {
                    i0 += 1;
                } else {
                    j = (u32)i1 + (1U << (52 - j0));
                    if (j < (u32)i1) i0 += 1; /* carry */
                    i1 = (s32)j;
                }
            }
            i1 &= (s32)~i;
        }
    }
    INSERT_WORDS(x, i0, i1);
    return x;
}
