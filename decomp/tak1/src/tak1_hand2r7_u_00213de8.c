/* Derived from libgcc fp-bit.c (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u64 q[4];
} Unp_213de8;

extern void av1_fn_00213b08(void *a0, void *a1);
extern void *av1_fn_00213ba8(void *a0, void *a1, void *a2);
extern u64 av1_fn_002139d8(void *a0);

u64 func_00213DE8(u64 a0, u64 a1) {
    Unp_213de8 s0;
    Unp_213de8 s1;
    Unp_213de8 s2;
    av1_fn_00213b08(&a0, &s0);
    av1_fn_00213b08(&a1, &s1);
    return av1_fn_002139d8(av1_fn_00213ba8(&s0, &s1, &s2));
}
