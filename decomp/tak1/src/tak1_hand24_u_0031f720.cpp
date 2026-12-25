#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 v; } Vector;

typedef struct {
    u8 pad_000[0x30];
    s32 table;           /* 0x030: virtual functions */
    u8 pad_034[0xc];
    Vector position;     /* 0x040 */
    u8 pad_050[0x30];
    ps2_u128 velocity;   /* 0x080 */
    ps2_u128 turn_speed; /* 0x090 */
    u8 pad_0a0[0x1d5];
    bool turning_x, turning_y, turning_z; /* 0x275 */
    u8 pad_278[0x48];
    ps2_u128 rotation;   /* 0x2c0 */
    u8 pad_2d0[0x252];
    bool busy;             /* 0x522 */
    u8 pad_523[0x31];
    f32 speed;           /* 0x554 */
} Actor;

typedef struct {
    s32 actor;           /* 0x00: Actor */
    s32 state;           /* 0x04 */
    s32 target;          /* 0x08: Actor */
    s32 target_point;    /* 0x0c: Vector */
    Vector place;        /* 0x10 */
    Vector goal;         /* 0x20 */
    f32 radius;          /* 0x30 */
    f32 radius_squared;  /* 0x34 */
    u8 history[8];       /* 0x38 */
    u8 pad_40[0xc];
    f32 speed;           /* 0x4c */
    f32 turn_speed;      /* 0x50 */
    u8 pad_54[4];
    s32 go_animation;    /* 0x58 */
    s32 left_animation;  /* 0x5c */
    s32 right_animation; /* 0x60 */
    s32 blocked;         /* 0x64: three bits for each direction tried */
    s32 unk_68;
    u8 pad_6c[0x14];
    bool turn_moving;      /* 0x80 */
    bool stop_at_goal;     /* 0x81 */
    bool snap_to_radius;   /* 0x82 */
    u8 pad_83;
    bool avoid;          /* 0x84 */
    bool use_target;       /* 0x85 */
    bool turned_left;      /* 0x86 */
    bool keep_going;       /* 0x87 */
    bool predict;          /* 0x88: aim ahead of a moving target */
} Walk;

#define ACTOR(walk) ((Actor *)PS2_PTR((walk)->actor))
#define TARGET(walk) ((const Actor *)PS2_PTR((walk)->target))
#define TARGET_POINT(walk) ((const Vector *)PS2_PTR((walk)->target_point))

/* Bits of `blocked`, three for each direction. */
#define AHEAD 0x7
#define LEFT_45 0x38
#define LEFT_90 0x1c0
#define RIGHT_45 0xe00
#define RIGHT_90 0x7000

extern "C" {
extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* 2 pi */
extern const f32 av1_g_0042b860; /* the radians in a degree */
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern f32 av1_fn_00321548(void *actor, const void *goal, f32 radius); /* how far to look */
extern s32 av1_fn_0031fdc8(void *self, f32 angle, f32 distance, s32 first); /* is that way free? */
extern void av1_fn_00320988(void *self, s32 first, f32 angle, f32 distance); /* go that way */
void func_0031F720(Walk *self);
}

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 minus_x(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_MMI_W0_F(r, d); return r; }
static __inline__ f32 minus_z(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); PS2_MMI_PEXTUW_Z_W2_NV(r, d); return r; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 ones(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 with_y(ps2_u128 v, ps2_u128 y) { PS2_VU0J_VBCK_VF0(add, y, y, v, y); return v; }
/* x * x + z * z */
static __inline__ f32 flat_square(ps2_u128 v) {
    f32 r;
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_VBC(add, z, x, v, v, v);
    PS2_VU0J_QMFC2(r, v);
    return r;
}
/* x * x + y * y + z * z */
static __inline__ f32 square(ps2_u128 v) {
    ps2_u128 one = ones(), sq;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_V3(mul, xyzw, sq, v, v);
    PS2_VU0J_ADDAY_T(acc, sq);
    PS2_VU0J_MADDZK_T(one, one, acc, sq);
    PS2_VU0J_QMFC2(r, one);
    return r;
}
static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 to_float(s32 bits) { f32 v; PS2_FPU_MTC1(v, bits); return v; }
static __inline__ s32 to_bits(f32 v) { s32 bits; PS2_FPU_MFC1(bits, v); return bits; }
static __inline__ f32 root(f32 v) { f32 r; PS2_FPU_SQRT_S(r, v); return to_float(to_bits(r)); }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ bool is_facing(const Walk *self, f32 angle) {
    return magnitude(wrap_angle(lane_y(ACTOR(self)->rotation) - angle)) < av1_g_0042b860 * 10.0f;
}
static __inline__ f32 angle_to(const Walk *self, ps2_u128 goal) {
    return av1_fn_0037cdc8(minus_x(goal, ACTOR(self)->position.v), minus_z(goal, ACTOR(self)->position.v));
}
static __inline__ f32 angle_to_goal(const Walk *self) {
    if (self->target != 0) return angle_to(self, TARGET(self)->position.v);
    if (self->target_point != 0) return angle_to(self, TARGET_POINT(self)->v);
    return angle_to(self, self->goal.v);
}

/* Steers a walk around obstacles: straight on when that is free, else 45 or 90 degrees to a side; then follows its goal. */
void func_0031F720(Walk *self) {
    if (self->avoid) {
        f32 distance = av1_fn_00321548(ACTOR(self), &self->goal, self->radius);

        if (distance > 0.1f) {
            f32 angle;

            self->unk_68 = 0;
            self->blocked = 0;
            angle = angle_to_goal(self);
            av1_fn_0031fdc8(self, angle, distance, 1);
            if (self->blocked & AHEAD) {
                f32 turns[4];
                s32 firsts[4], bits[4];
                s32 i;
                bool right = wrap_angle(lane_y(ACTOR(self)->rotation) - angle) <= 0.0f;

                if (is_facing(self, angle)) {
                    if ((self->blocked & 2) && !(self->blocked & 4)) {
                        right = true;
                    } else if (!(self->blocked & 2) && (self->blocked & 4)) {
                        right = false;
                    }
                }
                if (right) {
                    turns[0] = -(av1_g_0042b860 * 45.0f);
                    turns[1] = av1_g_0042b860 * 45.0f;
                    turns[2] = -(av1_g_0042b860 * 90.0f);
                    turns[3] = av1_g_0042b860 * 90.0f;
                    firsts[0] = 0x200;
                    firsts[1] = 8;
                    firsts[2] = 0x1000;
                    firsts[3] = 0x40;
                    bits[0] = RIGHT_45;
                    bits[1] = LEFT_45;
                    bits[2] = RIGHT_90;
                    bits[3] = LEFT_90;
                } else {
                    turns[0] = av1_g_0042b860 * 45.0f;
                    turns[1] = -(av1_g_0042b860 * 45.0f);
                    turns[2] = av1_g_0042b860 * 90.0f;
                    turns[3] = -(av1_g_0042b860 * 90.0f);
                    firsts[0] = 8;
                    firsts[1] = 0x200;
                    firsts[2] = 0x40;
                    firsts[3] = 0x1000;
                    bits[0] = LEFT_45;
                    bits[1] = RIGHT_45;
                    bits[2] = LEFT_90;
                    bits[3] = RIGHT_90;
                }
                for (i = 0; i < 4; i++) {
                    if (av1_fn_0031fdc8(self, angle + turns[i], distance, firsts[i])) {
                        self->turned_left = turns[i] > 0.0f;
                        return;
                    }
                }
                for (i = 2; i < 4; i++) {
                    if ((self->blocked & bits[i]) != bits[i]) {
                        av1_fn_00320988(self, firsts[i], angle + turns[i], distance);
                        self->turned_left = turns[i] > 0.0f;
                        return;
                    }
                }
                av1_fn_00320988(self, firsts[2], angle + turns[2], distance);
                self->turned_left = turns[2] > 0.0f;
                return;
            }
        }
    }
    self->keep_going = false;
    if (self->use_target) self->keep_going = true;
    self->use_target = false;
    if (ACTOR(self)->speed != self->speed) self->keep_going = true;
    if (self->target != 0) {
        ps2_u128 place = TARGET(self)->position.v;
        ps2_u128 now = place;

        if (self->predict && flat_square(TARGET(self)->velocity) > 0.1f * 0.1f) {
            f32 seconds = root(flat_square(sub(ACTOR(self)->position.v, now))) / ACTOR(self)->speed;

            place = add(place, scaled(TARGET(self)->velocity, smaller(seconds, 0.25f)));
            place = with_y(place, now);
        }
        if (square(sub(place, self->place.v)) > 0.0001f) self->keep_going = true;
        self->place.v = place;
    } else if (self->target_point != 0) {
        if (square(sub(TARGET_POINT(self)->v, self->place.v)) > 0.0001f) self->keep_going = true;
        self->place.v = TARGET_POINT(self)->v;
    } else {
        self->place.v = self->goal.v;
    }
}
