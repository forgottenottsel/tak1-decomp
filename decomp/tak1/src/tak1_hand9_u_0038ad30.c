/* Derived from newlib (mprec.c d2b, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An integer of any size, in 32-bit words from the lowest. */
typedef struct {
    s32 next;
    s32 k; /* room for 1 << k words */
    s32 room;
    s32 sign;
    s32 used;
    u32 x[1];
} Bigint;

typedef union {
    f64 d;
    struct {
        u32 lo, hi;
    } w;
} Double;

extern void *av1_fn_00389fc0(void *reent, s32 k); /* allocates a Bigint */
extern s32 av1_fn_0038a368(u32 *y);               /* shifts out the trailing zero bits, returns how many */
extern s32 av1_fn_0038a2e0(u32 x);                /* number of leading zero bits */

#define BIAS 1023
#define P 53 /* bits of precision */

/* The significant bits of |value| as an integer, scaled by 2**(*e); *bits gets how many there are. */
void *func_0038AD30(void *reent, f64 value, s32 *e, s32 *bits) {
    Double d;
    Bigint *b;
    s32 exponent, i, k;
    u32 *x, y, z;

    d.d = value;
    b = (Bigint *)av1_fn_00389fc0(reent, 1);
    x = b->x;
    z = d.w.hi & 0xfffff;
    d.w.hi &= 0x7fffffff;
    exponent = (s32)(d.w.hi >> 20);
    if (exponent) z |= 0x100000;
    y = d.w.lo;
    if (y != 0) {
        k = av1_fn_0038a368(&y);
        if (k) {
            x[0] = y | z << (32 - k);
            z >>= k;
        } else {
            x[0] = y;
        }
        i = b->used = (x[1] = z) ? 2 : 1;
    } else {
        k = av1_fn_0038a368(&z);
        x[0] = z;
        i = b->used = 1;
        k += 32;
    }
    if (exponent) {
        *e = exponent - BIAS - (P - 1) + k;
        *bits = P - k;
    } else { /* a denormal */
        *e = exponent - BIAS - (P - 1) + 1 + k;
        *bits = 32 * i - av1_fn_0038a2e0(x[i - 1]);
    }
    return b;
}
