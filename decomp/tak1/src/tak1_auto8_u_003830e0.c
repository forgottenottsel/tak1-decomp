/* Derived from newlib stdlib atexit.c (atexit), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_g_003ea4dc[];
extern s32 av1_fn_00383240(s32 size);
#define R ((u8 *)PS2_PTR(av1_g_003ea4dc[0]))
typedef struct {
    s32 next;
    s32 ind;
    s32 fns[32];
} atexit_t;
s32 func_003830E0(s32 fn)
{
    atexit_t *p;
    if ((p = (atexit_t *)PS2_PTR(*(s32 *)(R + 0x148))) == 0) {
        p = (atexit_t *)(R + 0x14c);
        *(s32 *)(R + 0x148) = PS2_ADDR(p);
    }
    if (p->ind >= 32) {
        if ((p = (atexit_t *)PS2_PTR(av1_fn_00383240(sizeof(atexit_t)))) == 0) {
            return -1;
        }
        {
            u8 *r = R;
            p->ind = 0;
            p->next = *(s32 *)(r + 0x148);
            *(s32 *)(r + 0x148) = PS2_ADDR(p);
        }
    }
    p->fns[p->ind++] = fn;
    return 0;
}
