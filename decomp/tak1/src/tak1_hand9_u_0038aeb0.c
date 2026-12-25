/* Derived from newlib (mprec.c ratio, from David M. Gay's dtoa), reconstructed from the retail binary.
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

#define DIV av1_fn_00214150
extern f64 DIV(f64 a, f64 b);
extern f64 av1_fn_0038ab98(void *a, s32 *e); /* top bits of a, as a value from 1 to 2 */

/* Approximately a / b. */
f64 func_0038AEB0(void *arg_a, void *arg_b) {
    Bigint *a = (Bigint *)arg_a;
    Bigint *b = (Bigint *)arg_b;
    Double da, db;
    s32 k, ka, kb;

    da.d = av1_fn_0038ab98(a, &ka);
    db.d = av1_fn_0038ab98(b, &kb);
    k = ka - kb + 32 * (a->used - b->used);
    if (k > 0) {
        da.w.hi += (u32)(k * 0x100000);
    } else {
        k = -k;
        db.w.hi += (u32)(k * 0x100000);
    }
    return DIV(da.d, db.d);
}
