/* Built with -fno-regmove, as its neighbour 0x1b2620: both are exact only with it, and no promoted function between
 * 0x1acec8 and 0x1be8b0 breaks with it. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 * pi */
extern f32 av1_g_0042b848; /* pi / 2 */
extern u8 av1_g_0043f9a0[];

typedef struct {
    u8 pad_00[0x1c];
    f32 seconds;         /* 0x1c: length of this frame */
} Clock;

typedef struct {
    u8 pad_00[0x20];
    ps2_u128 target;     /* 0x20 */
    ps2_u128 position;   /* 0x30 */
    f32 angle;           /* 0x40 */
    u8 pad_44[0xc];
    ps2_u128 target_goal; /* 0x50 */
    ps2_u128 goal;       /* 0x60 */
    f32 angle_goal;      /* 0x70 */
    u8 pad_74[4];
    f32 distance;        /* 0x78 */
} Camera;

/* An angle between minus pi and pi. */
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

static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

static __inline__ f32 vu0_cos(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

/* The game's own number: a float that travels in a general register. */
static __inline__ s32 number(f32 value) { s32 bits; PS2_FPU_MFC1(bits, value); return bits; }
static __inline__ f32 value_of(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
static __inline__ ps2_u128 vec_divide(ps2_u128 v, s32 by) { return vec_scale(v, 1.0f / value_of(by)); }
static __inline__ ps2_u128 minus_x(ps2_u128 v, f32 d) {
    ps2_u128 t;
    PS2_VU0J_QMTC2(t, d);
    PS2_VU0J_VBCK(sub, x, x, t, v, t);
    PS2_VU0J_VBCK_VF0(add, x, x, v, t);
    return v;
}

static __inline__ ps2_u128 minus_z(ps2_u128 v, f32 d) {
    ps2_u128 t;
    PS2_VU0J_QMTC2(t, d);
    PS2_VU0J_VBCK(sub, x, z, t, v, t);
    PS2_VU0J_VBCK_VF0(add, z, x, t, t);
    PS2_VU0J_VBCK_VF0(add, x, z, v, t);
    return v;
}

static __inline__ ps2_u128 plus_y(ps2_u128 v, f32 d) {
    ps2_u128 t;
    PS2_VU0J_QMTC2(t, d);
    PS2_VU0J_VBCK(add, y, x, t, t, v);
    PS2_VU0J_VBCK_VF0(add, x, y, v, t);
    return v;
}

/* Turns the camera a step toward its goal angle and eases it toward its place behind the target. The game wraps the three
 * angles but does not use the results. */
void func_001B2FE8(Camera *self) {
    f32 left, turn, step;
    wrap_angle(self->angle_goal);
    wrap_angle(self->angle);
    left = turn = self->angle_goal - self->angle;
    wrap_angle(left);
    step = av1_g_0042b848 * ((const Clock *)(const void *)av1_g_0043f9a0)->seconds;
    if (turn > 0.0f) {
        left = turn - step;
        if (left < 0.0f) {
            left = 0.0f;
        }
    } else if (turn < 0.0f) {
        left = turn + step;
        if (left > 0.0f) {
            left = 0.0f;
        }
    }
    self->angle = self->angle_goal - left;
    self->goal = self->target;
    self->goal = minus_x(self->goal, self->distance * vu0_sin(self->angle));
    self->goal = minus_z(self->goal, self->distance * vu0_cos(self->angle));
    self->goal = plus_y(self->goal, 2.5f);
    self->position = vec_add(self->position, vec_divide(vec_sub(self->goal, self->position), number(8.0f)));
    self->target = vec_add(self->target, vec_divide(vec_sub(self->target_goal, self->target), number(8.0f)));
}
