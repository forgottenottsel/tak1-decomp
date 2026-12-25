/* Derived from newlib (mprec.c b2d, from David M. Gay's dtoa), reconstructed from the retail binary.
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

extern s32 av1_fn_0038a2e0(u32 x); /* number of leading zero bits */

#define TOP_BITS 11 /* of the high word, holding sign and exponent */
#define ONE 0x3ff00000

/* The top 53 bits of a as a value from 1 to 2; *e gets the bits used in its top word. */
f64 func_0038AB98(void *arg_a, s32 *e) {
    Bigint *a = (Bigint *)arg_a;
    u32 *xa, *xa0, w, y, z;
    s32 k;
    Double d;

    xa0 = a->x;
    xa = xa0 + a->used;
    y = *--xa;
    k = av1_fn_0038a2e0(y);
    *e = 32 - k;
    if (k < TOP_BITS) {
        d.w.hi = ONE | y >> (TOP_BITS - k);
        w = xa > xa0 ? *--xa : 0;
        d.w.lo = y << ((32 - TOP_BITS) + k) | w >> (TOP_BITS - k);
    } else {
        z = xa > xa0 ? *--xa : 0;
        if (k -= TOP_BITS) {
            d.w.hi = ONE | y << k | z >> (32 - k);
            y = xa > xa0 ? *--xa : 0;
            d.w.lo = z << k | y >> (32 - k);
        } else {
            d.w.hi = ONE | y;
            d.w.lo = z;
        }
    }
    return d.d;
}
