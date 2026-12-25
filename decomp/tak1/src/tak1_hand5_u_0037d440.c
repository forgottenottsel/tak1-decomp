#include "ps2_vu0_mmi.h"

/* Derived from newlib libm (SunPro fdlibm), reconstructed from the retail binary.
 * Altered source version: not the original newlib/fdlibm software.
 * Copyright (C) 1993 by Sun Microsystems, Inc. SPDX-License-Identifier: SunPro
 * See THIRD_PARTY_NOTICES.md. */
#include "ps2_types.h"

extern f32 av1_fn_00214640(u64 arg_a);
extern s32 av1_fn_002143d0(u64 a0, u64 a1);
extern s32 av1_fn_003806f0(void *p);
extern s32 av1_fn_00380918(f32 x);
extern s32 av1_fn_00380a28(f32 x);
extern u64 av1_g_0041e2c8;
extern u64 av1_g_0041e888;
extern f64 av1_gd_0041e888;
extern const s32 av1_g_0041e890;
extern u64 av1_fn_00212798(f32 arg_a);
extern u64 av1_fn_00213e40(u64 arg_a, u64 arg_b);
extern u64 av1_fn_00213ea8(u64 a0, u64 a1);
extern u8 av1_g_0041e2c0[];
extern f32 av1_fn_0037ed60(f32 x, f32 y);
extern u64 av1_fn_00380718(u64 a0);
extern f64 av1_fnd_00380718(f64 a0);
extern s32 *av1_fn_00380be0(void);

struct math_exc_37d440 {
    s32 type;
    s32 name; /* const char * */
    u64 arg1;
    u64 arg2;
    union { f64 d; u64 u; } retval;
    s32 err;
};

f32 func_0037D440(f32 x, f32 y) {
    f32 z;
    s32 ver;
    struct math_exc_37d440 exc;

    z = av1_fn_0037ed60(x, y);
    ver = av1_g_0041e890;
    if (ver == -1 || av1_fn_00380a28(y)) {
        return z;
    }
    if (av1_fn_00380a28(x)) {
        if (y == 0.0f) {
            exc.type = 1;
            exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
            exc.err = 0;
            exc.arg1 = av1_fn_00212798(x);
            exc.arg2 = av1_fn_00212798(y);
            exc.retval.u = av1_fn_00212798(x);
            if (ver == 2) {
                exc.retval.d = 1.0;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 33;
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        }
        return z;
    }
    if (x == 0.0f) {
        if (y == 0.0f) {
            exc.type = 1;
            exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
            exc.err = 0;
            exc.arg1 = av1_fn_00212798(x);
            exc.arg2 = av1_fn_00212798(y);
            exc.retval.d = 0.0;
            if (ver != 0) {
                exc.retval.d = 1.0;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 33;
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        }
        if (av1_fn_00380918(y) && y < 0.0f) {
            exc.type = 1;
            exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
            exc.err = 0;
            exc.arg1 = av1_fn_00212798(x);
            exc.arg2 = av1_fn_00212798(y);
            if (ver == 0) {
                exc.retval.d = 0.0;
            } else {
                exc.retval.u = av1_fn_00213e40(0, av1_g_0041e888);
            }
            if (av1_g_0041e890 == 2) {
                *av1_fn_00380be0() = 33;
            } else if (!av1_fn_003806f0(&exc)) {
                *av1_fn_00380be0() = 33;
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        }
        return z;
    }
    if (!av1_fn_00380918(z)) {
        if (av1_fn_00380918(x) && av1_fn_00380918(y)) {
            if (av1_fn_00380a28(z)) {
                exc.type = 1;
                exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
                exc.err = 0;
                exc.arg1 = av1_fn_00212798(x);
                exc.arg2 = av1_fn_00212798(y);
                if (ver == 0) {
                    exc.retval.d = 0.0;
                } else {
                    exc.retval.u = av1_g_0041e2c8;
                }
                if (av1_g_0041e890 == 2) {
                    *av1_fn_00380be0() = 33;
                } else if (!av1_fn_003806f0(&exc)) {
                    *av1_fn_00380be0() = 33;
                }
                if (exc.err != 0) {
                    *av1_fn_00380be0() = exc.err;
                }
                return av1_fn_00214640(exc.retval.u);
            } else {
                exc.type = 3;
                exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
                exc.err = 0;
                exc.arg1 = av1_fn_00212798(x);
                exc.arg2 = av1_fn_00212798(y);
                if (ver == 0) {
                    exc.retval.d = 3.40282346638528859812e+38;
                    y = (f32)((f64)y * 0.5);
                    if ((f64)x < 0.0
                        && av1_fnd_00380718((f64)y) != (f64)y) {
                        exc.retval.d = -3.40282346638528859812e+38;
                    }
                } else {
                    f64 hv = av1_gd_0041e888;
                    exc.retval.d = hv;
                    y = (f32)((f64)y * 0.5);
                    if ((f64)x < 0.0
                        && av1_fnd_00380718((f64)y) != (f64)y) {
                        exc.retval.d = -hv;
                    }
                }
                if (av1_g_0041e890 == 2) {
                    *av1_fn_00380be0() = 34;
                } else if (!av1_fn_003806f0(&exc)) {
                    *av1_fn_00380be0() = 34;
                }
            }
            if (exc.err != 0) {
                *av1_fn_00380be0() = exc.err;
            }
            return av1_fn_00214640(exc.retval.u);
        }
    }
    if (z == 0.0f && av1_fn_00380918(x) && av1_fn_00380918(y)) {
        exc.type = 4;
        exc.name = PS2_ADDR((const char *)av1_g_0041e2c0);
        exc.err = 0;
        exc.arg1 = av1_fn_00212798(x);
        exc.arg2 = av1_fn_00212798(y);
        exc.retval.d = 0.0;
        if (av1_g_0041e890 == 2) {
            *av1_fn_00380be0() = 34;
        } else if (!av1_fn_003806f0(&exc)) {
            *av1_fn_00380be0() = 34;
        }
        if (exc.err != 0) {
            *av1_fn_00380be0() = exc.err;
        }
        return av1_fn_00214640(exc.retval.u);
    }
    return z;
}
