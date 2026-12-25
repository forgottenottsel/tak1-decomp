#include "ps2_vu0_mmi.h"

/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"
extern f32 av1_fn_0037ec30(f32 x);
extern s32 av1_g_0041e890;
extern s32 av1_fn_00380a28(f32 x);
extern u8 av1_g_0041e2b0[];
extern u64 av1_fn_00212798(f32 x);
extern u64 av1_fn_00213e40(u64 a0, u64 a1);
extern u64 av1_g_0041e888;
extern s32 *av1_fn_00380be0(void);
extern s32 av1_fn_003806f0(void *p);
extern f32 av1_fn_00214640(u64 a0);

struct Exc_37d2f0 {
    s32 type;
    s32 name; /* u8 * */
    u64 arg1;
    u64 arg2;
    u64 retval;
    s32 err;
};

f32 func_0037D2F0(f32 x) {
    f32 z;
    struct Exc_37d2f0 exc;
    s32 mode;

    z = av1_fn_0037ec30(x);
    mode = av1_g_0041e890;
    if (mode != -1 && !av1_fn_00380a28(x) && x <= 0.0f) {
        exc.name = PS2_ADDR(av1_g_0041e2b0);
        exc.err = 0;
        exc.arg1 = exc.arg2 = av1_fn_00212798(x);
        if (mode == 0) {
            { union { f64 d; u64 u; } h; h.d = -3.40282346638528859812e+38; exc.retval = h.u; }
        } else {
            exc.retval = av1_fn_00213e40(0, av1_g_0041e888);
        }
        if (x == 0.0f) {
            exc.type = 2;
            if (av1_g_0041e890 == 2) {
                *av1_fn_00380be0() = 0x22;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 0x21;
            }
        } else {
            exc.type = 1;
            if (av1_g_0041e890 == 2) {
                *av1_fn_00380be0() = 0x21;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 0x21;
            }
        }
        if (exc.err != 0) {
            *av1_fn_00380be0() = exc.err;
        }
        return av1_fn_00214640(exc.retval);
    }
    return z;
}
