#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_gp_0042b840;
extern f32 av1_gp_0042b844;
extern void av1_fn_002fb280(s32 a0, f32 x, f32 *out_sin, f32 *out_cos);

void func_002FB2E8(s32 a0, f32 *s, f32 *c, f32 x) {
    f32 buf[2];
    if (x > 20.0f || x < -20.0f) x = 0.0f;
    while (x > av1_gp_0042b840) x -= av1_gp_0042b844;
    while (x <= -av1_gp_0042b844) x += av1_gp_0042b844;
    if (x < -2.35618997f) {
        av1_fn_002fb280(a0, x + av1_gp_0042b844, &buf[0], &buf[1]);
        *s = -buf[0];
        *c = -buf[1];
    } else if (x < -0.785398006f) {
        av1_fn_002fb280(a0, x + 1.57079601f, &buf[0], &buf[1]);
        *s = -buf[1];
        *c = buf[0];
    } else if (x <= 0.785398006f) {
        av1_fn_002fb280(a0, x, s, c);
    } else if (x < 2.35618997f) {
        av1_fn_002fb280(a0, x - 1.57079601f, &buf[0], &buf[1]);
        *s = buf[1];
        *c = -buf[0];
    } else {
        av1_fn_002fb280(a0, x - av1_gp_0042b844, &buf[0], &buf[1]);
        *s = -buf[0];
        *c = -buf[1];
    }
}
