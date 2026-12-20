/* Derived from libgcc libgcc2.c (__fixsfdi) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <stdint.h>
#endif
extern s64 av1_s6sdk_00391538(f32 x);
#undef AV1_S6SDK_KERNEL_GUARD
s64 av1_sdk_00391408(f32 x) {
    if (x < 0.0f) {
        return -av1_s6sdk_00391538(-x);
    }
    return av1_s6sdk_00391538(x);
}
