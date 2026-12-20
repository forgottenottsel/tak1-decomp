/* Derived from libgcc libgcc2.c (__terminate) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s6vt_g8w_003e410c_grfn av1_s6vt_g8w_003e410c_grfn_003e410c
#endif
#if !defined(__mips__)
#include <string.h>
typedef void (*Av1S6VtRaw0Fn)(void);
#else
typedef void (*Av1S6VtRaw0Fn)(void);
#endif

extern Av1S6VtRaw0Fn av1_s6vt_g8w_003e410c_grfn[4];
void av1_vt_00212a78(void) { av1_s6vt_g8w_003e410c_grfn[0](); }
