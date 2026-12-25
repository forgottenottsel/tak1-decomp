/* Derived from libgcc libgcc2.c (__muldi3) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h" /* PS2_EE_MULTU */

typedef union {
    s64 ll;
    struct { s32 low, high; } s;
} LongLong;

/* The low 64 bits of a 64-bit product. */
s64 func_00217278(s64 u, s64 v) {
    LongLong w, uu, vv;

    uu.ll = u;
    vv.ll = v;
    PS2_EE_MULTU(w.s.high, w.s.low, (u32)uu.s.low, (u32)vv.s.low);
    w.s.high += (s32)((u32)uu.s.low * (u32)vv.s.high + (u32)uu.s.high * (u32)vv.s.low);
    return w.ll;
}
