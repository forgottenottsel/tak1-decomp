/* Derived from GCC cp/exception.cc (__cp_exception_info) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s6c1_c_00212b58_p av1_s6c1_c_00212b58_p_00212b58
#endif
extern void * av1_s6c1_c_00212b58_p(void);
u32 av1_s6c1_fn_002146f8(void) {
    void * res;
    res = av1_s6c1_c_00212b58_p();
    return (*(u32 *)((u8 *)res) + 8);
}
