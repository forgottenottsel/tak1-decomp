#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00214640(u64 arg_a);
extern f32 av1_fn_0037e6b8(f32 x, f32 y);
extern s32 av1_fn_003806f0(void *p);
extern s32 av1_fn_00380a28(f32 x);
extern s32 av1_g_0041e890;
extern u64 av1_fn_00212798(f32 arg_a);
extern u8 av1_g_0041e290[];
extern u64 av1_g_0041e298;
extern s32 *av1_fn_00380be0(void);

struct math_exc {
    s32 type;
    s32 name; /* const char * */
    u64 arg1;
    u64 arg2;
    u64 retval;
    s32 err;
};

f32 func_0037D068(f32 x, f32 y) {
    f32 z;
    s32 ver;
    struct math_exc exc;

    z = av1_fn_0037e6b8(x, y);
    ver = av1_g_0041e890;
    if (ver == -1 || av1_fn_00380a28(y) || av1_fn_00380a28(x)) {
        return z;
    }
    if (y == 0.0f) {
        exc.type = 1;
        exc.name = PS2_ADDR((const char *)av1_g_0041e290);
        exc.err = 0;
        exc.arg1 = av1_fn_00212798(x);
        exc.arg2 = av1_fn_00212798(y);
        if (ver == 0) {
            exc.retval = av1_fn_00212798(x);
        } else {
            exc.retval = av1_g_0041e298;
        }
        if (av1_g_0041e890 == 2 || !av1_fn_003806f0(&exc)) {
            *av1_fn_00380be0() = 33;
        }
        if (exc.err != 0) {
            *av1_fn_00380be0() = exc.err;
        }
        return av1_fn_00214640(exc.retval);
    }
    return z;
}
