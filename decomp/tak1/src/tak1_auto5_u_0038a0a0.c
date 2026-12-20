/* Derived from newlib (mprec.c multadd, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Bigint_0038A0A0 {
    s32 next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0038A0A0;

extern void *av1_fn_00389fc0(s32, s32);
extern void *av1_fn_00380c84(void *, void *, s32);
extern void av1_fn_0038a068(s32, void *);

void *func_0038A0A0(s32 a0, u8 *b, s32 m, s32 a) {
    s32 i;
    s32 wds;
    u32 *x;
    u32 xi;
    u32 y;
    u32 z;
    u8 *b1;
    wds = *(s32 *)(b + 0x10);
    x = (u32 *)(b + 0x14);
    i = 0;
    do {
        xi = *x;
        y = (xi & 0xffff) * m + a;
        z = (xi >> 16) * m + (y >> 16);
        a = z >> 16;
        *x++ = (z << 16) + (y & 0xffff);
    } while (++i < wds);
    if (a != 0) {
        if (wds >= *(s32 *)(b + 8)) {
            b1 = av1_fn_00389fc0(a0, *(s32 *)(b + 4) + 1);
            av1_fn_00380c84(b1 + 0xc, b + 0xc, *(s32 *)(b + 0x10) * 4 + 8);
            av1_fn_0038a068(a0, b);
            b = b1;
        }
        ((Bigint_0038A0A0 *)b)->x[wds++] = a;
        *(s32 *)(b + 0x10) = wds;
    }
    return b;
}
