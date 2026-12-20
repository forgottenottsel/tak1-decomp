/* Derived from libgcc frame.c (decode_sleb128) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ee_math.h"
#include "libgcc_eh.h"
#include "ps2_types.h"
const u8 *opentak_decode_sleb128(const u8 *p, s32 *out_val) {
    u32 shift = 0;
    u32 result = 0;
    u8 byte;
    do {
        byte = *p++;
        result |= (u32)(byte & 0x7fU) << shift;
        shift += 7;
    } while ((byte & 0x80U) != 0);
    if ((shift < 32U) && ((byte & 0x40U) != 0)) {
        result |= ~((1U << shift) - 1U);
    }
    *out_val = (s32)result;
    return p;
}
