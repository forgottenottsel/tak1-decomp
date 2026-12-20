/* Derived from libgcc libgcc2.c (eh_context_initialize) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s7pr_g_003e4110_w av1_s7pr_g_003e4110_w_003e4110
#endif
#if !defined(__mips__)
#include <string.h>
#else
#endif
#if defined(__mips__)
#undef AV1_S7PR_DEF_GRID_OP
#else
#endif
#if !defined(__mips__)
static inline void av1_s7pr_wr_u32(void *base, s32 off, u32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
#define AV1_S7PR_WR_U32(b, o, v) av1_s7pr_wr_u32((b), (o), (v))
#endif
extern void av1_s7pr_00212ba8(void);
#if !defined(__mips__)
extern u8 av1_s7pr_g_003e4110[];
void av1_s7pr_00212b80(void) {
    AV1_S7PR_WR_U32(av1_s7pr_g_003e4110, 0, 0x00212ba8U);
    av1_s7pr_00212ba8();
}
#else /* __mips__ */
extern void (*av1_s7pr_g_003e4110_w)(void);
void av1_s7pr_00212b80(void) {
    void (*fn)(void) = av1_s7pr_00212ba8;
    av1_s7pr_g_003e4110_w = fn;
    fn();
}
#endif
