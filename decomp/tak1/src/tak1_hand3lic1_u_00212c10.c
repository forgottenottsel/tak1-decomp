/* Derived from libgcc libgcc2.c (__get_dynamic_handler_chain) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s6vt_g8w_003e4110_grrfn av1_s6vt_g8w_003e4110_grrfn_003e4110
#endif
#if !defined(__mips__)
#include <string.h>
typedef s32 (*Av1S6VtRawRet0Fn)(void);
#else
typedef s32 (*Av1S6VtRawRet0Fn)(void);
#endif
extern Av1S6VtRawRet0Fn av1_s6vt_g8w_003e4110_grrfn[4];
s32 av1_vt_00212c10(void) { return av1_s6vt_g8w_003e4110_grrfn[0]() + 4; }
