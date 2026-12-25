#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b860;
extern void av1_fn_001f4370(s32 probe, s32 target, f32 *dist, f32 *side);

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    s32 dot;
    f32 sq;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_T(acc, d);
    PS2_VU0J_MADDZK_T(one, one, acc, d);
    PS2_VU0J_QMFC2(dot, one);
    PS2_FPU_MTC1(sq, dot);
    return ((union { f32 f; s32 i; }){__builtin_sqrtf(sq)}).i;
}

/* Degrees to radians. */
static __inline__ f32 radians(f32 deg) {
    return deg * av1_g_0042b860;
}

/* Adjusts a mover's speed and turn scale near its target; with `steer`, also sets its turn rate from the angle. */
void func_001F0CF0(s32 self, f32 *speed, f32 *turn, s32 active, s32 steer, f32 angle) {
    f32 dist[2];
    f32 len;
    f32 k;
    f32 a;
    if (active == 0) return;
    av1_fn_001f4370(self + 232, *(s32 *)PS2_PTR(self + 4152), &dist[0], &dist[1]);
    if (dist[0] < 5.0f) return;
    PS2_FPU_MTC1(len, vec_len(*(ps2_u128 *)PS2_PTR(*(s32 *)PS2_PTR(self) + 976)));
    if (steer != 0) {
        *speed *= 0.55f;
        *turn = 1.1f;
        k = len * 0.22222222f;
        if (1.0f < k) k = 1.0f;
        k += 1.0f;
        *speed *= k;
        PS2_FPU_ABS_S(a, angle);
        if (len < 1.0f && radians(10.0f) < a) {
            a = 0.45f;
        } else {
            a = a / radians(125.0f);
            if (1.0f < a) a = 1.0f;
            a = a * a;
            a = 1.0f - a * 0.7f;
        }
        *(u8 *)PS2_PTR(self + 4293) = 0;
        *(f32 *)PS2_PTR(self + 4056) = *(f32 *)PS2_PTR(self + 4260) * a;
    } else {
        *speed *= 0.9f;
        *turn *= 0.9f;
    }
}
