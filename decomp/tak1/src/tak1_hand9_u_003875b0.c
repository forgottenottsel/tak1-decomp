#include "ps2_vu0_mmi.h"

/* Derived from newlib libm e_log10.c (__ieee754_log10) (SunPro fdlibm), reconstructed from the retail binary.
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
#define GET_HIGH_WORD(i, d)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        (i) = (s32)shape.parts.high;   \
    } while (0)
#define SET_HIGH_WORD(d, v)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        shape.parts.high = (u32)(v);   \
        (d) = shape.value;             \
    } while (0)

/* The FPU is single precision only: double arithmetic is done by library calls. */
#define ADD av1_fn_00213de8
extern f64 ADD(f64 a, f64 b); /* a + b */
#define MUL av1_fn_00213ea8
extern f64 MUL(f64 a, f64 b); /* a * b */
#define FROM_INT av1_fn_00214420
extern f64 FROM_INT(s32 i);

extern f64 av1_fn_00386f98(f64 x); /* natural logarithm */
extern const f64 av1_g_0041efd0;   /* -infinity */

#define TWO54 1.80143985094819840000e+16
#define IVLN10 4.34294481903251816668e-01
#define LOG10_2_HI 3.01029995663611771306e-01
#define LOG10_2_LO 3.69423907715893078616e-13

/* Decimal logarithm, from the exponent and the natural logarithm of the rest. */
f64 func_003875B0(f64 x) {
    f64 y, z, rest;
    s32 i, k, hx;
    u32 lx;

    EXTRACT_WORDS(hx, lx, x);
    k = 0;
    if (hx < 0x00100000) { /* x < 2**-1022 */
        if (((hx & 0x7fffffff) | lx) == 0) return av1_g_0041efd0;
        if (hx < 0) return 0.0; /* the logarithm of a negative number: no NaN in this build */
        k -= 54;
        x = MUL(x, TWO54);
        GET_HIGH_WORD(hx, x);
    }
    if (hx >= 0x7ff00000) return ADD(x, x);
    k += (hx >> 20) - 1023;
    i = (s32)(((u32)k & 0x80000000U) >> 31);
    hx = (hx & 0x000fffff) | ((0x3ff - i) << 20);
    y = FROM_INT(k + i);
    SET_HIGH_WORD(x, hx);
    rest = av1_fn_00386f98(x);
    z = ADD(MUL(y, LOG10_2_LO), MUL(rest, IVLN10));
    return ADD(z, MUL(y, LOG10_2_HI));
}
