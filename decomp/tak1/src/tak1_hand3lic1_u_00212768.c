/* Derived from libgcc fp-bit.c (__make_fp) (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>
#else
#endif
#if defined(__mips__)
#undef AV1_S7PR_DEF_GRID_OP
#else
#endif
extern void av1_s7pr_00212500(void *p);
void av1_s7pr_00212768(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 arr[4];
    arr[0] = a0;
    arr[1] = a1;
    arr[2] = a2;
    arr[3] = a3;
    av1_s7pr_00212500(arr);
}
