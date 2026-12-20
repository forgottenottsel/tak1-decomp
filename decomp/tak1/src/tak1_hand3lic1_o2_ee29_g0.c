#include "ps2_types.h"

extern u8 av1_s9w13s2_g_002147c0[];
extern void **av1_s9w13s2_fn_00212b58(void);
extern void *av1_m2c_c1_fn_00383240(s32);
extern void *av1_s9w13s2_fn_00214778(s32 a0);
extern void av1_m2c_c1_fn_00212a78(void);
extern void av1_m2c_c1_fn_00380e38(void *dst, s32 val, u32 len);

/* Derived from libgcc libgcc2.c (new_eh_context) (GCC 2.95), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
void *av1_m2c_c1_00212ad8(void) {
    void *temp_v0;

    temp_v0 = av1_m2c_c1_fn_00383240(0x18);
    if (temp_v0 == NULL) {
        av1_m2c_c1_fn_00212a78();
    }
    av1_m2c_c1_fn_00380e38(temp_v0, 0, 0x18U);
    (*(void **)((u8 *)(temp_v0) + (4))) = (void *) (((u8 *)(temp_v0)) + 0x10);
    return temp_v0;
}
/* Derived from GCC cp/exception.cc (__cp_push_exception) (GCC 2.95 C++ runtime, built into libgcc.a), reconstructed from the retail binary.
 * Altered source version: not the original GCC source.
 * Copyright (C) Free Software Foundation, Inc.
 * SPDX-License-Identifier: GPL-2.0-or-later WITH GCC-exception-2.0
 * See THIRD_PARTY_NOTICES.md, LICENSES/GPL-2.0-or-later.txt and LICENSES/GCC-exception-2.0.txt. */
void av1_s9w13s2_00214830(s32 a0, s32 a1, s32 a2) {
    void *obj;
    void **head;

    obj = av1_s9w13s2_fn_00214778(0x30);
    *(s32 *)((u8 *)obj + 0xC) = a1;
    *(s32 *)((u8 *)obj + 0x10) = a2;
    *(s32 *)((u8 *)obj + 0x8) = a0;
    *(s32 *)((u8 *)obj + 0x28) = a0;
    *(s64 *)((u8 *)obj + 0x20) = 0;
    *(s32 *)((u8 *)obj + 0x14) = 0;
    *(u8 **)((u8 *)obj + 0x0) = av1_s9w13s2_g_002147c0;
    *(s16 *)((u8 *)obj + 0x4) = 4;
    *(s16 *)((u8 *)obj + 0x6) = 1;
    head = av1_s9w13s2_fn_00212b58();
    *(void **)((u8 *)obj + 0x18) = *head;
    *head = obj;
}
