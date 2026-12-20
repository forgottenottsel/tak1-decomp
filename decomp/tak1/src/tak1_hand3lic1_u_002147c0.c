/* Derived from GCC cp/exception.cc (__cplus_type_matcher) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s8ph_c_00216520_p3 av1_s8ph_c_00216520_p3_00216520
#endif

#if defined(__mips__)
typedef s32 av1_s8ph_intptr_t;
#define AV1_S8PH_E29_RD_PTR32(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S8PH_E29_RD_S16(b, o)        (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#else
#include <stdint.h>
#include <string.h>
typedef intptr_t av1_s8ph_intptr_t;
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_E29_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_E29_UNUSED
#endif
extern void av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
static inline AV1_S8PH_E29_UNUSED s16 av1_s8ph_e29_rd_s16(const void *b, s32 o) {
    s16 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_E29_UNUSED s32 av1_s8ph_e29_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
#define AV1_S8PH_E29_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#define AV1_S8PH_E29_WR_PTR32(b, o, v)   av1_s8ph_ptr32_write((b), (o), (v))
#define AV1_S8PH_E29_RD_S16(b, o)        av1_s8ph_e29_rd_s16((b), (o))
#define AV1_S8PH_E29_RD_S32(b, o)        av1_s8ph_e29_rd_s32((b), (o))
#endif
#if defined(__mips__)
typedef void (*Av1S8PhNoRetFn)(void) __attribute__((noreturn));
extern Av1S8PhNoRetFn av1_s8ph_g_003e410c;
extern Av1S8PhNoRetFn av1_s8ph_g_003e4704;
#else
extern void (*av1_s8ph_g_003e410c)(void);
extern void (*av1_s8ph_g_003e4704)(void);
#endif
extern void *av1_s8ph_c_00216520_p3(void *a0, void *a1, s32 a2);
extern s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5);
/* 0x00214698 (24B) */
#if defined(__mips__)
__attribute__((noreturn))
#endif
void av1_s8ph_00214698(void) {
#if defined(__mips__)
    av1_s8ph_g_003e410c();
#else
    if (av1_s8ph_g_003e410c != NULL) {
        av1_s8ph_g_003e410c();
    }
#endif
}
/* 0x002146e0 (24B) */
#if defined(__mips__)
__attribute__((noreturn))
#endif
void av1_s8ph_002146e0(void) {
#if defined(__mips__)
    av1_s8ph_g_003e4704();
#else
    if (av1_s8ph_g_003e4704 != NULL) {
        av1_s8ph_g_003e4704();
    }
#endif
}
/* 0x002147c0 (108B) */
void *av1_s8ph_002147c0(void *a0, void *(*fn)(void), const void *a2) {
    void *res;
    if (a2 != NULL && AV1_S8PH_E29_RD_S16(a2, 4) != 4) {
        return NULL;
    }
    if (fn == (void *(*)(void))(av1_s8ph_intptr_t)-1) {
        return AV1_S8PH_E29_RD_PTR32(a0, 8);
    }
    res = av1_s8ph_c_00216520_p3(
        fn(),
        AV1_S8PH_E29_RD_PTR32(a0, 12),
        AV1_S8PH_E29_RD_S32(a0, 40)
    );
    if (res != NULL) {
        AV1_S8PH_E29_WR_PTR32(a0, 8, res);
    }
    return res;
}
