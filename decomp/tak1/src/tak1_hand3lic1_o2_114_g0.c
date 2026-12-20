#include "ps2_types.h"

extern s32 av1_m2c_c1_fn_00389bf0(s32, s16);

/* Derived from newlib stdio stdio.c (__sclose), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
void av1_m2c_c1_00382440(void *arg0) {
    av1_m2c_c1_fn_00389bf0((*(s32 *)((u8 *)(arg0) + (0x54))), (*(s16 *)((u8 *)(arg0) + (0xE))));
}
