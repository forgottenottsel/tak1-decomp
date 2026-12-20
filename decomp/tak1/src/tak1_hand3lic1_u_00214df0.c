/* Derived from libgcc frame.c (decode_uleb128) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ee_math.h"
#include "libgcc_eh.h"
#include "ps2_types.h"

const u8 *opentak_decode_uleb128(const u8 *p, u32 *out_val) {
    u32 result;
    u32 shift = 0;
    u8 byte = *p++;
    result = (u32)(byte & 0x7fU);
    if ((byte & 0x80U) != 0) {
        do {
            byte = *p++;
            shift += 7;
            result |= (u32)(byte & 0x7fU) << shift;
        } while ((byte & 0x80U) != 0);
    }
    *out_val = result;
    return p;
}
