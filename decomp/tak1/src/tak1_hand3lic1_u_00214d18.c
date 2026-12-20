/* Derived from GCC cp/exception.cc (__tf13bad_exception (typeinfo fn)) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s8ph_c_00215ec0_vppp av1_s8ph_c_00215ec0_vppp_00215ec0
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
typedef struct {
    const void *name;
    const void *vt;
    const void *base;
    u32 pad;
} Av1S8PhSiTypeInfo;
#if defined(__mips__)
extern Av1S8PhTypeInfo av1_s8ph_g_0042d290;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ecb0;
#else
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d290[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecb0[16];
#endif
extern const u8 av1_s8ph_ro_0040d280[];
extern const u8 av1_s8ph_ro_0040d290[];
extern void  av1_s8ph_c_00215ec0_vppp(void *a0, const void *a1, void *a2);
extern void  av1_s8ph_c_00215ee0_vpp(void *a0, const void *a1);
extern s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5);
void *av1_s8ph_00214db0(void);
#if defined(__mips__)
#define AV1_S8PH_SI_TI(gvar, base_tf, ro_name, base_ti) \
    { \
        Av1S8PhSiTypeInfo *p = &(gvar); \
        if (p->name == NULL) { \
            (base_tf)(); \
            av1_s8ph_c_00215ec0_vppp(p, (ro_name), &(base_ti)); \
        } \
        return p; \
    }
#else
#define AV1_S8PH_SI_TI(gvar, base_tf, ro_name, base_ti) \
    { \
        if (AV1_S8PH_E29_RD_PTR32((gvar), 0) == NULL) { \
            (base_tf)(); \
            av1_s8ph_c_00215ec0_vppp((gvar), (ro_name), (base_ti)); \
        } \
        return (gvar); \
    }
#endif
void *av1_s8ph_00214d18(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ecb0, av1_s8ph_00214db0, av1_s8ph_ro_0040d280, av1_s8ph_g_0042d290);
}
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
