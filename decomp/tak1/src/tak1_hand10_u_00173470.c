#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern f32 av1_fn_0037cdc8(f32 x, f32 z);
extern f32 av1_g_0043f9bc[]; /* seconds in this frame */
extern f32 av1_g_0042b840;  /* pi */
extern f32 av1_g_0042b844;  /* 2 * pi */
extern s32 av1_fn_00136bf8(s32 players, ps2_u128 position, f32 *distance);
extern s32 av1_gp_00421f38;
extern void av1_fn_002bdfe0(s32 thread, s32 stack, f32 value);
extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern void av1_fn_0030b700(s32 out, f32 value);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_g_0042b840) {
        a += av1_g_0042b844;
    }
    while (a > av1_g_0042b840) {
        a -= av1_g_0042b844;
    }
    return a;
}

/* `turn` limited to at most `step` either way. */
static __inline__ f32 limit_turn(f32 turn, f32 step) {
    f32 size;
    PS2_FPU_ABS_S(size, turn);
    if (size < step) step = size;
    if (turn < 0.0f) step = -step;
    return step;
}

/* Signed shortest turn from `angle` to `goal`. The two wrapped inputs are not used, only the wrapped difference. */
static __inline__ f32 angle_between(f32 goal, f32 angle) {
    f32 turn;
    wrap_angle(goal);
    turn = goal - angle;
    wrap_angle(angle);
    return wrap_angle(turn);
}

/* Script op: turns an angle toward the nearest player at the popped speed, stores it and pushes it. */
void func_00173470(s32 thread, s32 stack) {
    f32 distance;
    f32 speed = av1_fn_002be0f8(thread, stack);
    f32 angle = av1_fn_002be0f8(thread, stack);
    s32 out = av1_fn_002be098(thread, stack);
    s32 self = S32AT(thread, 0xc8);
    f32 seconds = av1_g_0043f9bc[0];
    s32 player = av1_fn_00136bf8(av1_gp_00421f38, QAT(self, 0x40), &distance);

    if (player != 0) {
        ps2_u128 to = vec_sub(QAT(player, 0x40), QAT(self, 0x40));
        f32 turn = angle_between(av1_fn_0037cdc8(vec_x(to), vec_z(to)), angle);
        angle += limit_turn(turn, speed * seconds);
        if (out != 0) av1_fn_0030b700(out, angle);
    }
    av1_fn_002bdfe0(thread, stack, angle);
}
