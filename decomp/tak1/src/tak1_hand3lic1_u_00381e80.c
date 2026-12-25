/* Derived from newlib stdio fwalk.c (_fwalk), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
struct Elem_381e80 {
    u8 pad0[0xc];
    s16 on;
    u8 pad0e[0x58 - 0xe];
};
struct Node_381e80 {
    s32 next; /* struct Node_381e80 * */
    s32 count;
    s32 items; /* struct Elem_381e80 * */
};
s32 func_00381E80(u8 *self, s32 (*cb)(void *)) {
    s32 acc = 0;
    struct Node_381e80 *n = (struct Node_381e80 *)(self + 0x1d8);
    struct Elem_381e80 *e;
    s32 i;

    if (n != 0) {
        do {
            i = n->count;
            i--;
            e = (struct Elem_381e80 *)PS2_PTR(n->items);
            while (i >= 0) {
                if (e->on != 0) {
                    acc |= cb(e);
                }
                i--;
                e++;
            }
            n = (struct Node_381e80 *)PS2_PTR(n->next);
        } while (n != 0);
    }
    return acc;
}
