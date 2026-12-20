/* Derived from GCC cp/exception.cc (__tf9exception (typeinfo fn)) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s8ph_c_00215ee0_vpp av1_s8ph_c_00215ee0_vpp_00215ee0
#endif
#if defined(__mips__)
#define AV1_S8PH_E29_RD_PTR32(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#else
#include <stdint.h>
#include <string.h>
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
#define AV1_S8PH_E29_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#endif
typedef struct {
    const void *name;
    const void *vt;
} Av1S8PhTypeInfo;
#if defined(__mips__)
extern Av1S8PhTypeInfo av1_s8ph_g_0042d290;
#else
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d290[8];
#endif
extern const u8 av1_s8ph_ro_0040d290[];
extern void  av1_s8ph_c_00215ee0_vpp(void *a0, const void *a1);
extern s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5);
void *av1_s8ph_00214db0(void);
void *av1_s8ph_00214db0(void) {
#if defined(__mips__)
    Av1S8PhTypeInfo *p = &av1_s8ph_g_0042d290;
    if (p->name == NULL) {
        av1_s8ph_c_00215ee0_vpp(p, av1_s8ph_ro_0040d290);
    }
    return p;
#else
    if (AV1_S8PH_E29_RD_PTR32(av1_s8ph_g_0042d290, 0) == NULL) {
        av1_s8ph_c_00215ee0_vpp(av1_s8ph_g_0042d290, av1_s8ph_ro_0040d290);
    }
    return av1_s8ph_g_0042d290;
#endif
}
