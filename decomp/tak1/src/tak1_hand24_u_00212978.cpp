/* Derived from GCC cp/new2.cc (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"

/* free */
extern "C" {
void av1_fn_00383290(void *memory);
}

/* operator delete[] */
extern "C" void func_00212978(void *memory) throw() {
    if (memory) av1_fn_00383290(memory);
}
