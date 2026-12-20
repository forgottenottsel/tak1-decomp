/* Derived from libgcc libgcc2.c (eh_context_static) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern void *av1_fn_00380e38(void *, s32, u32);
extern u8 av1_g_00435290[];
extern s32 av1_g_004352a0;
extern u8 av1_g_004352a8[];
u8 *func_00212BA8(void) {
if (av1_g_004352a0 == 0) {
av1_g_004352a0 = 1;
av1_fn_00380e38(av1_g_00435290, 0, 16);
*(s32 *)(av1_g_00435290 + 4) = (s32)PS2_ADDR(av1_g_004352a8);
}
return av1_g_00435290;
}
