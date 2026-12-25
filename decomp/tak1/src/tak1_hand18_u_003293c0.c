#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Something that turns towards an angle over time; the vectors hold one value for each axis. */
typedef struct {
    u8 pad_000[0x90];
    ps2_u128 turn_speed;    /* 0x090 */
    u8 pad_0a0[0x1d4];
    u8 moved;               /* 0x274 */
    u8 turning_x;           /* 0x275 */
    u8 turning_y;           /* 0x276 */
    u8 turning_z;           /* 0x277 */
    u8 has_delay;           /* 0x278 */
    u8 pad_279[0x47];
    ps2_u128 rotation;      /* 0x2c0 */
    ps2_u128 goal;          /* 0x2d0 */
    ps2_u128 delay;         /* 0x2e0 */
} Actor;

/* pi, 2 pi and the radians in a degree */
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;
extern f32 av1_g_0042b860;
extern void av1_fn_00328578(void *self, f32 angle);

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ void set_y(ps2_u128 *v, f32 value) { PS2_VU0J_SETI_K(y, *v, value); }
static __inline__ s32 is_nonzero(ps2_u128 v) { return lane_x(v) != 0.0f || lane_y(v) != 0.0f || lane_z(v) != 0.0f; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) {
        angle = 0.0f;
    }
    while (angle < -av1_g_0042b840) {
        angle += av1_g_0042b844;
    }
    while (angle > av1_g_0042b840) {
        angle -= av1_g_0042b844;
    }
    return angle;
}
static __inline__ s32 equal(f32 a, f32 b) { return a == b; }

/* Turn from one angle to another; almost half a turn backwards becomes a turn forwards. */
static __inline__ f32 turn_between(f32 from, f32 to) {
    f32 turn = wrap_angle(to - from);
    if (turn < av1_g_0042b860 + av1_g_0042b860 - av1_g_0042b840) {
        turn += av1_g_0042b844;
    }
    return turn;
}

/* Turns the actor to an angle about y at a speed, slowed down if the turn would take less than min_seconds. */
void func_003293C0(Actor *self, f32 angle, f32 speed, f32 delay, f32 min_seconds) {
    u8 same;
    f32 turn;

    angle = wrap_angle(angle);
    same = equal(lane_y(self->rotation), angle);
    if (same) {
        return;
    }
    set_y(&self->delay, delay);
    self->has_delay = is_nonzero(self->delay);
    if (speed == 0.0f) {
        av1_fn_00328578(self, angle);
        return;
    }
    turn = turn_between(lane_y(self->rotation), angle);
    if (min_seconds > 0.0f && __builtin_fabsf(turn / speed) < min_seconds) {
        speed = __builtin_fabsf(turn / min_seconds);
    }
    if (turn < 0.0f) {
        set_y(&self->turn_speed, -speed);
    } else {
        set_y(&self->turn_speed, speed);
    }
    set_y(&self->goal, angle);
    self->turning_y = 1;
}
