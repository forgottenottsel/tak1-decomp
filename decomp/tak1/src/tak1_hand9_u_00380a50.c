#include "ps2_vu0_mmi.h"

/* Derived from newlib libm sf_scalbn.c (scalbnf) (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

typedef union {
    f32 value;
    u32 bits;
} FloatShape;

#define GET_FLOAT_BITS(i, f)  \
    do {                      \
        FloatShape shape;     \
        shape.value = (f);    \
        (i) = (s32)shape.bits; \
    } while (0)
#define SET_FLOAT_BITS(f, i)  \
    do {                      \
        FloatShape shape;     \
        shape.bits = (u32)(i); \
        (f) = shape.value;    \
    } while (0)

extern f32 av1_fn_00380bb0(f32 x, f32 y); /* copysignf */

#define HUGE 1.0e+30f
#define TINY 1.0e-30f

/* x * 2**n, by changing the exponent. */
f32 func_00380A50(f32 x, s32 n) {
    s32 k, ix;

    GET_FLOAT_BITS(ix, x);
    k = (ix & 0x7f800000) >> 23;
    if (k == 0) { /* 0 or a denormal */
        if ((ix & 0x7fffffff) == 0) return x;
        x *= 33554432.0f; /* 2**25 */
        GET_FLOAT_BITS(ix, x);
        k = ((ix & 0x7f800000) >> 23) - 25;
        if (n < -50000) return TINY * x;
    }
    if (k == 0xff) return x + x; /* NaN or infinity */
    k = k + n;
    if (k > 0xfe) return HUGE * av1_fn_00380bb0(HUGE, x);
    if (k > 0) {
        SET_FLOAT_BITS(x, (ix & 0x807fffff) | (k << 23));
        return x;
    }
    if (k <= -25) {
        if (n > 50000) return HUGE * av1_fn_00380bb0(HUGE, x);
        return TINY * av1_fn_00380bb0(TINY, x);
    }
    k += 25;
    SET_FLOAT_BITS(x, (ix & 0x807fffff) | (k << 23));
    return x * 2.9802322388e-08f; /* 2**-25 */
}
