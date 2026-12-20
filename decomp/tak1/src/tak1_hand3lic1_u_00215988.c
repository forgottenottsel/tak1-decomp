/* Derived from libgcc frame.c (__register_frame_info_table) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
#include "ps2_types.h"
#if defined(__mips__)
#define av1_s7pr_g_004352c8_p av1_s7pr_g_004352c8_p_004352c8
#endif
#if !defined(__mips__)
#include <string.h>
static inline u8 *av1_s7pr_rd_ptr64(const void *base, s32 off) {
    u8 *v; memcpy(&v, (const u8 *)base + off, sizeof(v)); return v;
}
static inline void av1_s7pr_wr_ptr64(void *base, s32 off, const void *p) {
    memcpy((u8 *)base + off, &p, sizeof(p));
}
#define AV1_S7PR_RD_PTR64(b, o)    av1_s7pr_rd_ptr64((b), (o))
#define AV1_S7PR_WR_PTR64(b, o, v) av1_s7pr_wr_ptr64((b), (o), (v))
#else
#define AV1_S7PR_RD_PTR64(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_S7PR_WR_PTR64(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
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
#if !defined(__mips__)
extern u8 av1_s7pr_g_004352c8[];
void av1_s7pr_00215988(u32 a0, void *a1_p) {
    u8 *a1 = (u8 *)a1_p;
    AV1_S7PR_WR_U32(a1, 0x0c, a0);
    AV1_S7PR_WR_PTR64(a1, 0x14, AV1_S7PR_RD_PTR64(av1_s7pr_g_004352c8, 0));
    AV1_S7PR_WR_PTR64(av1_s7pr_g_004352c8, 0, a1);
    AV1_S7PR_WR_U32(a1, 0x08, a0);
    AV1_S7PR_WR_U32(a1, 0x00, 0U);
    AV1_S7PR_WR_U32(a1, 0x04, 0U);
    AV1_S7PR_WR_U32(a1, 0x10, 0U);
}
#else /* __mips__ */
typedef struct Av1S7PrObj1598 {
    u32 f00, f04, f08, f0c, f10;
    struct Av1S7PrObj1598 *f14;
} Av1S7PrObj1598;
extern Av1S7PrObj1598 *av1_s7pr_g_004352c8_p;
void av1_s7pr_00215988(u32 a0, Av1S7PrObj1598 *a1) {
    a1->f0c = a0;
    a1->f14 = av1_s7pr_g_004352c8_p;
    av1_s7pr_g_004352c8_p = a1;
    a1->f08 = a0;
    a1->f00 = 0;
    a1->f10 = 0;
    a1->f04 = 0;
}
#endif
