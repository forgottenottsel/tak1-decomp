/* Derived from newlib (mprec.c pow5mult, from David M. Gay's dtoa), reconstructed from the retail binary.
 * Altered source version. Copyright (C) 1991 by AT&T; dtoa permission notice.
 * SPDX-License-Identifier: LicenseRef-dtoa
 * See THIRD_PARTY_NOTICES.md and LICENSES/LicenseRef-dtoa.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Bigint_0038A678 {
    struct Bigint_0038A678 *next;
    s32 k;
    s32 maxwds;
    s32 sign;
    s32 wds;
    u32 x[1];
} Bigint_0038A678;

extern s32 av1_g_0041f518[];
extern void *av1_fn_0038a0a0(s32, void *, s32, s32);
extern void *av1_fn_0038a428(s32, s32);
extern void *av1_fn_0038a460(s32, void *, void *);
extern void av1_fn_0038a068(s32, void *);

void *func_0038A678(s32 ptr, Bigint_0038A678 *b, s32 k) {
    Bigint_0038A678 *b1;
    Bigint_0038A678 *p5;
    Bigint_0038A678 *p51;
    s32 i;
    if ((i = k & 3) != 0) {
        b = av1_fn_0038a0a0(ptr, b, av1_g_0041f518[i - 1], 0);
    }
    if (!(k >>= 2)) {
        return b;
    }
    if (!(p5 = *(Bigint_0038A678 **)PS2_PTR(ptr + 0x48))) {
        p5 = *(Bigint_0038A678 **)PS2_PTR(ptr + 0x48) = av1_fn_0038a428(ptr, 625);
        p5->next = 0;
    }
    for (;;) {
        if (k & 1) {
            b1 = av1_fn_0038a460(ptr, b, p5);
            av1_fn_0038a068(ptr, b);
            b = b1;
        }
        if (!(k >>= 1)) {
            break;
        }
        if (!(p51 = p5->next)) {
            p51 = p5->next = av1_fn_0038a460(ptr, p5, p5);
            p51->next = 0;
        }
        p5 = p51;
    }
    return b;
}
