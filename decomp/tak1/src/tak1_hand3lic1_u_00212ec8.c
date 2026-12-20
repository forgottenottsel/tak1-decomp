/* Derived from libgcc libgcc2.c (__eh_rtime_match) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s8ph_c_00212b58_pp0 av1_s8ph_c_00212b58_pp0_00212b58
#endif
#if defined(__mips__)
#define AV1_S8PH_E29_RD_PTR32(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#else
#include <stdint.h>
#include <string.h>
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
#define AV1_S8PH_E29_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#endif
extern void *av1_s8ph_c_00212b58_pp0(void);
s32 av1_s8ph_00212ec8(void *a0) {
    void *p = AV1_S8PH_E29_RD_PTR32(av1_s8ph_c_00212b58_pp0(), 0);
    s32 (*fn)(void *, void *, s32);
#if defined(__mips__)
    fn = (s32 (*)(void *, void *, s32))AV1_S8PH_E29_RD_PTR32(p, 0);
#else
    void *raw_fn = AV1_S8PH_E29_RD_PTR32(p, 0);
    fn = NULL;
    memcpy(&fn, &raw_fn, sizeof(fn));
#endif
    if (fn == NULL) {
        return 0;
    }
    return fn(p, a0, 0) != 0;
}
