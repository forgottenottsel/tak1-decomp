#include "ps2_vu0_mmi.h"

/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

extern f32 av1_fn_00214640(u64 arg_a);
extern f32 av1_fn_0037e400(f32 x);
extern s32 av1_fn_003806f0(void *p);
extern s32 av1_fn_00380918(f32 x);
extern s32 av1_g_0041e890;
extern u64 av1_g_0041e888;
extern u64 av1_fn_00212798(f32 arg_a);
extern u8 av1_g_0041e280[];
extern s32 *av1_fn_00380be0(void);

struct math_exc_37cef0 {
    s32 type;
    s32 name; /* const char * */
    u64 arg1;
    u64 arg2;
    union { f64 d; u64 u; } retval;
    s32 err;
};

f32 func_0037CEF0(f32 x) {
    f32 z;
    s32 ver;
    struct math_exc_37cef0 exc;

    z = av1_fn_0037e400(x);
    ver = av1_g_0041e890;
    if (ver == -1) {
        return z;
    }
    if (av1_fn_00380918(x)) {
        if (x > 8.8721679688e+01f) {
            exc.type = 3;
            exc.name = PS2_ADDR((const char *)av1_g_0041e280);
            exc.err = 0;
            exc.arg1 = exc.arg2 = av1_fn_00212798(x);
            if (ver == 0) {
                exc.retval.d = 3.40282346638528859812e+38;
            } else {
                exc.retval.u = av1_g_0041e888;
            }
            if (av1_g_0041e890 == 2) {
                *av1_fn_00380be0() = 34;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 34;
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        } else if (x < -1.0397208405e+02f) {
            exc.type = 4;
            exc.name = PS2_ADDR((const char *)av1_g_0041e280);
            exc.err = 0;
            exc.arg1 = exc.arg2 = av1_fn_00212798(x);
            exc.retval.d = 0.0;
            if (ver == 2 || !av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 34;
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        }
    }
    return z;
}
