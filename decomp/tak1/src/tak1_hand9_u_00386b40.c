#include "ps2_vu0_mmi.h"

/* Derived from newlib libm e_fmod.c (__ieee754_fmod) (SunPro fdlibm), reconstructed from the retail binary.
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
#define MUL av1_fn_00213ea8
extern f64 MUL(f64 a, f64 b); /* a * b */
#define DIV av1_fn_00214150
extern f64 DIV(f64 a, f64 b); /* a / b */

extern const f64 av1_g_0041ef48[]; /* 0.0 and -0.0 */
#define ZERO av1_g_0041ef48

/* The remainder of x / y with the sign of x, by shifting and subtracting. */
f64 func_00386B40(f64 x, f64 y) {
    s32 n, hx, hy, hz, ix, iy, sx, i;
    u32 lx, ly, lz;

    EXTRACT_WORDS(hx, lx, x);
    EXTRACT_WORDS(hy, ly, y);
    sx = hx & (s32)0x80000000;
    hx ^= sx;
    hy &= 0x7fffffff;

    /* y is 0 or NaN, or x is not finite */
    if ((hy | ly) == 0 || hx >= 0x7ff00000 || (hy | ((ly | -ly) >> 31)) > 0x7ff00000)
        return DIV(MUL(x, y), MUL(x, y));
    if (hx <= hy) {
        if (hx < hy || lx < ly) return x;
        if (lx == ly) return ZERO[(u32)sx >> 31];
    }

    /* The exponents of x and y. */
    if (hx < 0x00100000) {
        if (hx == 0) {
            for (ix = -1043, i = (s32)lx; i > 0; i <<= 1) ix -= 1;
        } else {
            for (ix = -1022, i = hx << 11; i > 0; i <<= 1) ix -= 1;
        }
    } else {
        ix = (hx >> 20) - 1023;
    }
    if (hy < 0x00100000) {
        if (hy == 0) {
            for (iy = -1043, i = (s32)ly; i > 0; i <<= 1) iy -= 1;
        } else {
            for (iy = -1022, i = hy << 11; i > 0; i <<= 1) iy -= 1;
        }
    } else {
        iy = (hy >> 20) - 1023;
    }

    /* Align both fractions. */
    if (ix >= -1022) {
        hx = 0x00100000 | (0x000fffff & hx);
    } else {
        n = -1022 - ix;
        if (n <= 31) {
            hx = (s32)(((u32)hx << n) | (lx >> (32 - n)));
            lx <<= n;
        } else {
            hx = (s32)(lx << (n - 32));
            lx = 0;
        }
    }
    if (iy >= -1022) {
        hy = 0x00100000 | (0x000fffff & hy);
    } else {
        n = -1022 - iy;
        if (n <= 31) {
            hy = (s32)(((u32)hy << n) | (ly >> (32 - n)));
            ly <<= n;
        } else {
            hy = (s32)(ly << (n - 32));
            ly = 0;
        }
    }

    n = ix - iy;
    while (n--) {
        hz = hx - hy;
        lz = lx - ly;
        if (lx < ly) hz -= 1;
        if (hz < 0) {
            hx = hx + hx + (s32)(lx >> 31);
            lx = lx + lx;
        } else {
            if ((hz | lz) == 0) return ZERO[(u32)sx >> 31];
            hx = hz + hz + (s32)(lz >> 31);
            lx = lz + lz;
        }
    }
    hz = hx - hy;
    lz = lx - ly;
    if (lx < ly) hz -= 1;
    if (hz >= 0) {
        hx = hz;
        lx = lz;
    }

    /* Back to a floating-point value. */
    if ((hx | lx) == 0) return ZERO[(u32)sx >> 31];
    while (hx < 0x00100000) {
        hx = hx + hx + (s32)(lx >> 31);
        lx = lx + lx;
        iy -= 1;
    }
    if (iy >= -1022) {
        hx = (hx - 0x00100000) | ((iy + 1023) << 20);
        INSERT_WORDS(x, hx | sx, lx);
    } else { /* a denormal */
        n = -1022 - iy;
        if (n <= 20) {
            lx = (lx >> n) | ((u32)hx << (32 - n));
            hx >>= n;
        } else if (n <= 31) {
            lx = ((u32)hx << (32 - n)) | (lx >> n);
            hx = sx;
        } else {
            lx = (u32)(hx >> (n - 32));
            hx = sx;
        }
        INSERT_WORDS(x, hx | sx, lx);
    }
    return x;
}
