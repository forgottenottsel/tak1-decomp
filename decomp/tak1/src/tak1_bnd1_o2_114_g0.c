#include "ps2_types.h"

extern s32 av1_fn_00381e80(void *self, void *cb);
extern u8 av1_g_00381ae0[];

/* Derived from newlib (stdio/findfp.c _cleanup_r), reconstructed from the retail binary.
 * Altered source version: not the original newlib software.
 * Copyright (c) 1990 The Regents of the University of California. SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */


void func_00381CF0(void *ptr) {
    av1_fn_00381e80(ptr, av1_g_00381ae0);
}
