/* Derived from newlib stdio findfp.c (std), reconstructed from the retail binary.
 * Altered source version: not the original newlib source.
 * Copyright (c) 1990, 1993 The Regents of the University of California.
 * SPDX-License-Identifier: BSD-3-Clause
 * See THIRD_PARTY_NOTICES.md and LICENSES/BSD-3-Clause.txt. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#if !defined(__mips__)
#include <stddef.h>
#include <stdint.h>
#endif
extern void av1_s6sdk_003822f0(void);
extern void av1_s6sdk_00382358(void);
extern void av1_s6sdk_003823d8(void);
extern void av1_s6sdk_00382440(void);
typedef void (*Av1S6SdkVoidFn)(void);
typedef struct Av1Sdk381BF0Obj {
    u32 f00;
    u32 f04;
    u32 f08;
    s16 f0c;
    s16 f0e;
    u32 f10;
    u32 f14;
    u32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    u32 pad30[9];
    u32 f54;
} Av1Sdk381BF0Obj;
void av1_libc_00381bf0(Av1Sdk381BF0Obj *obj, s16 a1, s16 a2, u32 a3) {
#if !defined(__mips__)
    if (obj == NULL) {
        return;
    }
#endif
    obj->f54 = a3;
    obj->f0c = a1;
    obj->f0e = a2;
    obj->f20 = PS2_ADDR(av1_s6sdk_003822f0);
    obj->f24 = PS2_ADDR(av1_s6sdk_00382358);
    obj->f28 = PS2_ADDR(av1_s6sdk_003823d8);
    obj->f2c = PS2_ADDR(av1_s6sdk_00382440);
    obj->f04 = 0U;
    obj->f08 = 0U;
    obj->f10 = 0U;
    obj->f18 = 0U;
    obj->f1c = PS2_ADDR(obj);
    obj->f00 = 0U;
}
