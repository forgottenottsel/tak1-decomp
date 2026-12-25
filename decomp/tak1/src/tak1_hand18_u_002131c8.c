/* Derived from libgcc libgcc2.c (copy_reg) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"

extern s32 av1_fn_00213140(s32 reg, void *frame, s32 inner);
extern void av1_fn_00380c84(s32 dst, s32 src, s32 size);

/* Bytes in one saved register: general registers are quadwords, the special ones above 63 doublewords, the rest words. */
#define REGISTER_SIZE(reg) ((reg) < 31 ? 16 : (reg) <= 63 ? 4 : 8)

/* Copies one saved register from the frame being unwound to the target frame. */
void func_002131C8(s32 reg, void *frame, void *target) {
    s32 from = av1_fn_00213140(reg, frame, 0);
    s32 to = av1_fn_00213140(reg, target, 0);

    av1_fn_00380c84(to, from, REGISTER_SIZE(reg));
}
