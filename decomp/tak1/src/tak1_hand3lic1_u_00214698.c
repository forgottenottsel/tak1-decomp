/* Derived from GCC cp/exception.cc (std::terminate) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#else
#include <stdint.h>
#include <string.h>
#endif
#if defined(__mips__)
typedef void (*Av1S8PhNoRetFn)(void) __attribute__((noreturn));
extern Av1S8PhNoRetFn av1_s8ph_g_003e410c;
#else
extern void (*av1_s8ph_g_003e410c)(void);
#endif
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
