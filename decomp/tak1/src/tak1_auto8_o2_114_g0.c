#include "ps2_types.h"

extern s32 av1_fn_003863a0(s32 a0, s32 a1, s32 a2);
extern s32 av1_g_003ea4dc[];
extern s32 av1_g_003ea840[];
extern s32 av1_g_003ea844[];
extern s32 av1_g_003eb56c[];
extern s64 av1_fn_00389ca8(s32 a0, s32 a1, s32 a2, s32 a3);
extern s64 av1_fn_00389d08(s32 a0, s32 a1, s32 a2, s32 a3);
extern s64 av1_fn_00389dc8(s32 a0, s32 a1, s32 a2, s32 a3);
extern void av1_fn_00383618(s32 a0);
extern void av1_fn_00383678(s32 a0);
extern void av1_fn_0038b480(s32 a0);

/* Derived from newlib (stdio __sread), reconstructed from the retail binary.
 * Altered source version: not the original newlib software.
 * Copyright (c) 1990 The Regents of the University of California. SPDX-License-Identifier: BSD-3-Clause
 * Full license text: LICENSES/BSD-3-Clause.txt; see THIRD_PARTY_NOTICES.md. */
s32 func_003822F0(u8 *fp, s32 buf, s32 n)
{
    s32 ret;
    ret = av1_fn_00389d08(*(s32 *)(fp + 0x54), *(s16 *)(fp + 0xe), buf, n);
    if (ret >= 0) {
        *(s32 *)(fp + 0x50) += ret;
    } else {
        *(u16 *)(fp + 0xc) &= ~0x1000;
    }
    return ret;
}
/* Derived from newlib (stdio __swrite), reconstructed from the retail binary.
 * Altered source version: not the original newlib software.
 * Copyright (c) 1990 The Regents of the University of California. SPDX-License-Identifier: BSD-3-Clause
 * Full license text: LICENSES/BSD-3-Clause.txt; see THIRD_PARTY_NOTICES.md. */
s32 func_00382358(u8 *fp, s32 buf, s32 n)
{
    if (*(u16 *)(fp + 0xc) & 0x100) {
        av1_fn_00389ca8(*(s32 *)(fp + 0x54), *(s16 *)(fp + 0xe), 0, 2);
    }
    *(u16 *)(fp + 0xc) &= ~0x1000;
    return av1_fn_00389dc8(*(s32 *)(fp + 0x54), *(s16 *)(fp + 0xe), buf, n);
}
/* Derived from newlib (stdio __sseek), reconstructed from the retail binary.
 * Altered source version: not the original newlib software.
 * Copyright (c) 1990 The Regents of the University of California. SPDX-License-Identifier: BSD-3-Clause
 * Full license text: LICENSES/BSD-3-Clause.txt; see THIRD_PARTY_NOTICES.md. */
s64 func_003823D8(u8 *fp, s32 off, s32 whence)
{
    s64 ret;
    ret = av1_fn_00389ca8(*(s32 *)(fp + 0x54), *(s16 *)(fp + 0xe), off, whence);
    if (ret == -1) {
        *(u16 *)(fp + 0xc) &= ~0x1000;
    } else {
        *(u16 *)(fp + 0xc) |= 0x1000;
        *(s32 *)(fp + 0x50) = ret;
    }
    return ret;
}
/* Derived from newlib (stdio reentrant wrapper around _impure_ptr), reconstructed from the retail binary.
 * Altered source version: not the original newlib software.
 * Copyright (c) 1990 The Regents of the University of California. SPDX-License-Identifier: BSD-3-Clause
 * Full license text: LICENSES/BSD-3-Clause.txt; see THIRD_PARTY_NOTICES.md. */
s32 func_003831E0(s32 a0, s32 a1)
{
    s32 ret;
    av1_fn_00383618(av1_g_003ea4dc[0]);
    ret = av1_fn_003863a0(av1_g_003ea4dc[0], a0, a1);
    av1_fn_00383678(av1_g_003ea4dc[0]);
    return ret;
}
void func_00383678(s32 a0)
{
    (void)a0;
    if (--av1_g_003ea844[0] == 0) {
        av1_g_003ea840[0] = -1;
        av1_fn_0038b480(av1_g_003eb56c[0]);
    }
}
