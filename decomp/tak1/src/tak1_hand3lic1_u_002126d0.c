/* Derived from libgcc fp-bit.c (__fixsfsi (float_to_si)) (GCC 2.95 soft-float support), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
extern void av1_fn_00212610(void *a0, void *a1);
struct Res { u32 status; u32 field4; s32 field8; u32 fieldc; };
u32 func_002126D0(f32 f12) {
    struct Res res;
    av1_fn_00212610(&f12, &res);
    if ((res.status ^ 2) == 0) return 0;
    if (res.status < 2) return 0;
    if (res.field4 != 0) return 0;
    if ((res.status ^ 4) == 0) return 0xffffffff;
    if (res.field8 < 0) return 0;
    if (res.field8 >= 0x20) return 0xffffffff;
    if (res.field8 < 0x1f) return res.fieldc >> (0x1e - res.field8);
    return res.fieldc << (res.field8 - 0x1e);
}
