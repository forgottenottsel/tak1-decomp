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
} Actor;

/* pi and 2 pi */
extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void vec_add_to(ps2_u128 *to, ps2_u128 v) { PS2_VU0J_V3(add, xyzw, *to, *to, v); }
static __inline__ void copy_x(ps2_u128 *to, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, x, x, *to, from); }
static __inline__ void copy_y(ps2_u128 *to, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, y, y, *to, from); }
static __inline__ void copy_z(ps2_u128 *to, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, z, z, *to, from); }
static __inline__ void copy_y_from_x(ps2_u128 *to, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, x, y, *to, from); }
static __inline__ s32 differs(f32 a, f32 b) { return a != b; }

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
/* Each angle of a vector wrapped. */
static __inline__ ps2_u128 wrap_angles(const ps2_u128 *v) {
    f32 x = wrap_angle(lane_x(*v));
    f32 y = wrap_angle(lane_y(*v));
    f32 z = wrap_angle(lane_z(*v));
    return vec_make(x, y, z);
}

/* Turns the actor by some angles at a speed for each axis; `turn` becomes the angles it ends up at. */
void func_00328798(Actor *self, ps2_u128 *turn, const ps2_u128 *speed) {
    ps2_u128 goal;
    u8 turns;

    vec_add_to(turn, self->rotation);
    goal = wrap_angles(turn);
    turns = differs(lane_x(self->rotation), lane_x(goal));
    if (turns) {
        copy_x(&self->turn_speed, *speed);
        copy_x(&self->goal, goal);
        self->turning_x = 1;
    }
    turns = differs(lane_y(self->rotation), lane_y(goal));
    if (turns) {
        /* The game copies the x angle here. */
        copy_y(&self->turn_speed, *speed);
        copy_y_from_x(&self->goal, goal);
        self->turning_y = 1;
    }
    turns = differs(lane_z(self->rotation), lane_z(goal));
    if (turns) {
        copy_z(&self->turn_speed, *speed);
        copy_z(&self->goal, goal);
        self->turning_z = 1;
    }
}
