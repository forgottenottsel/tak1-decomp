/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * ====================================================
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 *
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this
 * software is freely granted, provided that this notice
 * is preserved.
 * ====================================================
 */

#define GET_FLOAT_WORD(i, d)                \
    do {                                    \
        union { f32 value; u32 bits; } shape; \
        shape.value = (d);                  \
        (i) = (s32)shape.bits;                 \
    } while (0)

#define SET_FLOAT_WORD(d, i)                \
    do {                                    \
        union { f32 value; u32 bits; } shape; \
        shape.bits = (u32)(i);            \
        (d) = shape.value;                  \
    } while (0)

static const f32 one = 1.0f, tiny = 1.0e-30f;

/* __ieee754_sqrtf (fdlibm e_sqrtf.c): square root computed bit by bit. */
f32 func_0037F9D0(f32 x) {
    f32 z;
    s32 sign = (s32)0x80000000;
    u32 r;
    s32 ix, s, q, m, t, i;

    GET_FLOAT_WORD(ix, x);

    /* Inf and NaN */
    if ((ix & 0x7f800000) == 0x7f800000) {
        return x * x + x;
    }
    /* zero and negative numbers */
    if (ix <= 0) {
        if ((ix & (~sign)) == 0) {
            return x;
        } else if (ix < 0) {
            return (x - x) / (x - x);
        }
    }
    /* normalise */
    m = ix >> 23;
    if (m == 0) {
        for (i = 0; (ix & 0x00800000) == 0; i++) {
            ix <<= 1;
        }
        m -= i - 1;
    }
    m -= 127;
    ix = (ix & 0x007fffff) | 0x00800000;
    if (m & 1) {
        ix += ix;
    }
    m >>= 1;

    /* one result bit per step */
    ix += ix;
    q = s = 0;
    r = 0x01000000;
    while (r != 0) {
        t = s + (s32)r;
        if (t <= ix) {
            s = t + (s32)r;
            ix -= t;
            q += (s32)r;
        }
        ix += ix;
        r >>= 1;
    }

    /* round */
    if (ix != 0) {
        z = one - tiny;
        if (z >= one) {
            z = one + tiny;
            if (z > one) {
                q += 2;
            } else {
                q += (q & 1);
            }
        }
    }
    ix = (q >> 1) + 0x3f000000;
    ix += (m << 23);
    SET_FLOAT_WORD(z, ix);
    return z;
}
