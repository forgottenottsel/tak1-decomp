#include "ps2_vu0_mmi.h"

/* Derived from newlib libm s_rint.c (rint) (SunPro fdlibm), reconstructed from the retail binary.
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
#define INSERT_WORDS(d, hi, lo)        \
    do {                               \
        DoubleShape shape;             \
        shape.parts.high = (u32)(hi);  \
        shape.parts.low = (u32)(lo);   \
        (d) = shape.value;             \
    } while (0)
#define SET_HIGH_WORD(d, v)            \
    do {                               \
        DoubleShape shape;             \
        shape.value = (d);             \
        shape.parts.high = (u32)(v);   \
        (d) = shape.value;             \
    } while (0)

extern f64 av1_fn_00213de8(f64 a, f64 b); /* a + b */
extern f64 av1_fn_00213e40(f64 a, f64 b); /* a - b */
extern const f64 av1_g_0041e898[]; /* 2**52 and -2**52 */

/* (x + shift) - shift */
static __inline__ f64 drop_fraction(f64 x, f64 shift) {
    f64 sum = av1_fn_00213de8(shift, x);
    return av1_fn_00213e40(sum, shift);
}

/* Rounds to the nearest integer: adding and taking away 2**52 drops the fraction. */
f64 func_00380718(f64 x) {
    s32 i0, j0, sx;
    u32 i, i1;
    f64 t;

    EXTRACT_WORDS(i0, i1, x);
    sx = (i0 >> 31) & 1;
    j0 = ((i0 >> 20) & 0x7ff) - 0x3ff;
    if (j0 < 20) {
        if (j0 < 0) {
            if (((i0 & 0x7fffffff) | i1) == 0) return x;
            i1 |= (i0 & 0x0fffff);
            i0 &= 0xfffe0000;
            i0 |= ((i1 | -i1) >> 12) & 0x80000;
            SET_HIGH_WORD(x, i0);
            t = drop_fraction(x, av1_g_0041e898[sx]);
            GET_HIGH_WORD(i0, t);
            SET_HIGH_WORD(t, (i0 & 0x7fffffff) | (sx << 31));
            return t;
        } else {
            i = 0x000fffff >> j0;
            if (((i0 & i) | i1) == 0) return x; /* already an integer */
            i >>= 1;
            if (((i0 & i) | i1) != 0) {
                if (j0 == 19) i1 = 0x40000000;
                else i0 = (i0 & ~i) | (0x20000 >> j0);
            }
        }
    } else if (j0 > 51) {
        if (j0 == 0x400) return av1_fn_00213de8(x, x); /* infinity or NaN */
        return x;
    } else {
        i = 0xffffffffU >> (j0 - 20);
        if ((i1 & i) == 0) return x;
        i >>= 1;
        if ((i1 & i) != 0) i1 = (i1 & ~i) | (0x40000000 >> (j0 - 20));
    }
    INSERT_WORDS(x, i0, i1);
    return drop_fraction(x, av1_g_0041e898[sx]);
}
