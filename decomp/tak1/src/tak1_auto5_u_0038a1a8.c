/* Derived from newlib (mprec.c s2b, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Bigint_0038A1A8 {
    s32 next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0038A1A8;

extern void *av1_fn_00389fc0(s32, s32);
extern void *av1_fn_0038a0a0(s32, void *, s32, s32);

void *func_0038A1A8(s32 ptr, const char *s, s32 nd0, s32 nd, u32 y9) {
    Bigint_0038A1A8 *b;
    s32 i;
    s32 k;
    s32 x;
    s32 y;
    x = (nd + 8) / 9;
    for (k = 0, y = 1; x > y; y <<= 1, k++) {
    }
    b = av1_fn_00389fc0(ptr, k);
    b->x[0] = y9;
    b->wds = 1;
    i = 9;
    if (9 < nd0) {
        s += 9;
        do {
            b = av1_fn_0038a0a0(ptr, b, 10, *s++ - '0');
        } while (++i < nd0);
        s++;
    } else {
        s += 10;
    }
    for (; i < nd; i++) {
        b = av1_fn_0038a0a0(ptr, b, 10, *s++ - '0');
    }
    return b;
}
