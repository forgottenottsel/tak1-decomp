/* Derived from GCC cp/exception.cc (std::uncaught_exception) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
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
#define AV1_S8PH_E29_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_E29_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_E29_UNUSED
#endif
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
static inline AV1_S8PH_E29_UNUSED u32 av1_s8ph_e29_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
#define AV1_S8PH_E29_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#define AV1_S8PH_E29_RD_U32(b, o)        av1_s8ph_e29_rd_u32((b), (o))
#endif
extern void *av1_s8ph_c_00212b58_pp0(void);
s32 av1_s8ph_00214c70(void) {
    void *p = AV1_S8PH_E29_RD_PTR32(av1_s8ph_c_00212b58_pp0(), 0);
    s32 r = 0;
    if (p != NULL) {
        r = (AV1_S8PH_E29_RD_U32(p, 0x14) == 0U);
    }
    return r;
}
