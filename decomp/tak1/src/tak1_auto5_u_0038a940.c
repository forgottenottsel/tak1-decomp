/* Derived from newlib (mprec.c mdiff, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Bigint_0038A940 {
    s32 next; /* struct Bigint_0038A940 * */
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0038A940;

extern s32 av1_fn_0038a8d8(void *, void *);
extern void *av1_fn_00389fc0(s32, s32);

#define STOREINC_0038A940(a, b, c) (((u16 *)(a))[1] = (u16)(b), ((u16 *)(a))[0] = (u16)(c), (a)++)

void *func_0038A940(s32 ptr, Bigint_0038A940 *a, Bigint_0038A940 *b) {
    Bigint_0038A940 *c;
    s32 i, wa, wb;
    s32 borrow, y, z;
    u32 *xa, *xae, *xb, *xbe, *xc;
    i = av1_fn_0038a8d8(a, b);
    if (!i) {
        c = av1_fn_00389fc0(ptr, 0);
        c->x[0] = 0;
        c->wds = 1;
        return c;
    }
    if (i < 0) {
        c = a;
        a = b;
        b = c;
        i = 1;
    } else {
        i = 0;
    }
    c = av1_fn_00389fc0(ptr, a->k);
    c->sign = i;
    wa = a->wds;
    xa = a->x;
    xae = xa + wa;
    wb = b->wds;
    xb = b->x;
    xbe = xb + wb;
    xc = c->x;
    borrow = 0;
    do {
        y = (*xa & 0xffff) - (*xb & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) - (*xb++ >> 16) + borrow;
        borrow = z >> 16;
        STOREINC_0038A940(xc, z, y);
    } while (xb < xbe);
    while (xa < xae) {
        y = (*xa & 0xffff) + borrow;
        borrow = y >> 16;
        z = (*xa++ >> 16) + borrow;
        borrow = z >> 16;
        STOREINC_0038A940(xc, z, y);
    }
    while (!*--xc) {
        wa--;
    }
    c->wds = wa;
    return c;
}
