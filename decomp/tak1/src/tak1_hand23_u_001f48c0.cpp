#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 pad02; s32 run; } Method;
typedef struct { u8 pad000[0x90]; Method update; u8 pad098[0x10]; Method moved; } ActorMethods; /* 0x090, 0x0a8 */
typedef struct { ps2_u128 v; } Vector;
typedef struct { u8 pad00[0xa]; s16 number; } Animation;
typedef struct { u8 pad00[0xf0]; s32 playing; } Animator;
typedef struct {
    u8 pad0000[0x30];
    s32 methods;          /* 0x0030 */
    u8 pad0034[0xc];
    ps2_u128 position;    /* 0x0040 */
    u8 pad0050[0x30];
    ps2_u128 velocity;    /* 0x0080 */
    u8 pad0090[0x14];
    s32 animator;         /* 0x00a4 */
    u8 pad00a8[0x218];
    ps2_u128 rotation;    /* 0x02c0: an angle for each axis */
    u8 pad02d0[0xb4];
    f32 heading;          /* 0x0384 */
    u8 pad0388[0x3fa0];
    s32 held;             /* 0x4328: the actor being carried */
} Actor;
typedef struct { u8 pad000[0xfd8]; f32 speed; u8 pad_fdc[0x10]; u8 is_pushed; } Mover;
typedef struct {
    s32 actor;            /* 0x00 */
    u8 pad04[0x98];
    s32 mover;            /* 0x9c */
    u8 pada0[0x3c];
    u32 flags;            /* 0xdc */
} Carry;

enum { CARRY_LIFTING = 1, CARRY_IN_HANDS = 4, CARRY_PUTTING_DOWN = 0x10, CARRY_FREE = 0x200 };
enum { ANIMATION_WALK_CARRYING = 0x1802 };

#define ACTOR(address) ((Actor *)PS2_PTR(address))
#define MOVER(self) ((const Mover *)PS2_PTR((self)->mover))
#define METHODS(address) ((const ActorMethods *)PS2_PTR(ACTOR(address)->methods))
#define HELD(self) (ACTOR((self)->actor)->held)
#define PLAYING(actor) ((const Animation *)PS2_PTR(((const Animator *)PS2_PTR((actor)->animator))->playing))

extern "C" {
/* pi */
extern const f32 av1_g_0042b840;
/* 2 pi */
extern const f32 av1_g_0042b844;
/* radians in a degree */
extern const f32 av1_g_0042b860;
/* degrees in a radian */
extern const f32 av1_g_0042b864;
/* seconds since the last frame */
extern f32 av1_g_0043f9bc[];
/* "pelvis" */
extern const char av1_g_00423c68[];
extern s32 av1_fn_001c19a0(s32 actor, s32 animation, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001e71c8(s32 mover);
extern void av1_fn_002d24e0(const void *from, void *to, f32 degrees, f32 distance);
extern s32 av1_fn_002dcd88(s32 actor, const char *joint, u8 *number);
extern ps2_u128 av1_fn_002dd218(s32 actor, s32 joint);
extern void av1_fn_0030bee0(s32 actor, ps2_u128 position);
extern void av1_fn_00328578(s32 actor, f32 heading);
}

static inline f32 magnitude(f32 value) { f32 r; PS2_FPU_ABS_S(r, value); return r; }
static inline f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static inline ps2_u128 in_vector(f32 value) { ps2_u128 v; PS2_VU0J_QMTC2(v, value); return v; }
static inline ps2_u128 bits_of(ps2_u128 v) { ps2_u128 r; PS2_VU0J_QMFC2(r, v); return r; }
static inline ps2_u128 difference(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* The vector with one lane replaced, and one lane plus or minus a number. */
static inline ps2_u128 with_x(ps2_u128 v, ps2_u128 x) { PS2_VU0J_VBCK_VF0(add, x, x, v, x); return v; }
static inline void set_y(ps2_u128 *v, ps2_u128 y) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, y, r, y); *v = r; }
static inline ps2_u128 with_z(ps2_u128 v, ps2_u128 z) { PS2_VU0J_VBCK_VF0(add, x, z, v, z); return v; }
static inline ps2_u128 x_plus(ps2_u128 v, f32 by) { ps2_u128 x = in_vector(by); PS2_VU0J_VBC(add, x, x, x, v, x); return x; }
static inline ps2_u128 x_minus(ps2_u128 v, f32 by) { ps2_u128 x = in_vector(by); PS2_VU0J_VBC(sub, x, x, x, v, x); return x; }
static inline ps2_u128 z_plus(ps2_u128 v, f32 by) { ps2_u128 z = in_vector(by); PS2_VU0J_VBC(add, z, x, z, z, v); return z; }
static inline ps2_u128 z_minus(ps2_u128 v, f32 by) {
    ps2_u128 z = in_vector(by);
    PS2_VU0J_VBC(sub, x, z, z, v, z);
    PS2_VU0J_VBC_VF0(add, z, x, z, z);
    return z;
}
static inline ps2_u128 y_minus(ps2_u128 v, f32 by) {
    ps2_u128 y = in_vector(by);
    PS2_VU0J_VBC(sub, x, y, y, v, y);
    PS2_VU0J_VBC_VF0(add, y, x, y, y);
    return y;
}

/* Moves a point a step along an axis to make its distance there smaller, unless it is near enough. */
#define APPROACH(point, axis, distance, near_enough, step) { \
        f32 left = lane_##axis(distance); \
        if (__builtin_fabsf(left) > (near_enough)) { \
            if (left > 0.0f) { \
                point = with_##axis(point, axis##_minus(point, step)); \
            } else { \
                point = with_##axis(point, axis##_plus(point, step)); \
            } \
        } \
    }

/* Distances along the ground. */
static inline f32 size_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return __builtin_fabsf(f); }
static inline f32 size_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return __builtin_fabsf(f); }
static inline bool is_near(ps2_u128 distance, f32 near_enough) {
    return size_x(distance) < near_enough && size_z(distance) < near_enough;
}

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static inline f32 wrap_angle(f32 angle) {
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

/* Stops the actor being carried. */
static inline void stop(const Carry *self) {
    ps2_u128 none;
    PS2_MMI_ZERO_NV(none);
    ACTOR(HELD(self))->velocity = none;
}

/* Calls a virtual method: each table entry holds what to add to the object and the address. */
static inline void call(s32 actor, const Method *method) {
    PS2_CALLFN(void, (s32), method->run)(actor + method->delta);
}

/* Moves what an actor carries along with it: up into the hands, with them, or down in front of the actor. */
extern "C" void func_001F48C0(Carry *self) {
    f32 seconds = av1_g_0043f9bc[0];
    u8 joint;
    Vector goal;        /* where it goes in the hands, or the carrier's position */
    Vector place;       /* on the ground in front of the carrier */
    f32 step;
    ps2_u128 position;  /* of the actor being carried */

    if (self->flags & CARRY_LIFTING) {
        goal.v = ACTOR(self->actor)->position;
        step = seconds * 0.45f;
        position = ACTOR(HELD(self))->position;
        f32 turn_step = av1_g_0042b860 * 60.0f * seconds;
        av1_fn_002dcd88(self->actor, av1_g_00423c68, &joint);
        set_y(&goal.v, y_minus(av1_fn_002dd218(self->actor, joint), 0.25f));
        if (self->flags & CARRY_IN_HANDS) {
            position = goal.v;
            av1_fn_00328578(HELD(self), ACTOR(self->actor)->heading);
            if (MOVER(self)->speed != 0.0f && MOVER(self)->is_pushed
                && PLAYING(ACTOR(self->actor))->number != ANIMATION_WALK_CARRYING) {
                av1_fn_001c19a0(self->actor, ANIMATION_WALK_CARRYING, 0, 0, 0, 1);
            }
        } else {
            ps2_u128 distance;
            f32 heading, facing, turn;
            stop(self);
            distance = difference(position, goal.v);
            APPROACH(position, x, distance, 0.02f, step)
            APPROACH(position, z, distance, 0.02f, step)
            heading = wrap_angle(ACTOR(self->actor)->heading);
            facing = wrap_angle(lane_y(ACTOR(HELD(self))->rotation));
            turn = facing - heading;
            if (magnitude(turn) > av1_g_0042b860 * 5.0f) {
                if (turn > 0.0f) {
                    facing -= turn_step;
                } else {
                    facing += turn_step;
                }
                av1_fn_00328578(HELD(self), facing);
            }
        }
        av1_fn_0030bee0(HELD(self), bits_of(position));
        call(HELD(self), &METHODS(HELD(self))->moved);
        call(HELD(self), &METHODS(HELD(self))->update);
    } else if (self->flags & CARRY_PUTTING_DOWN) {
        ps2_u128 distance;
        goal.v = ACTOR(self->actor)->position;
        step = seconds * 3.0f;
        position = ACTOR(HELD(self))->position;
        av1_fn_002d24e0(&goal, &place, ACTOR(self->actor)->heading * av1_g_0042b864, 1.25f);
        distance = difference(position, place.v);
        APPROACH(position, x, distance, 0.2f, step)
        APPROACH(position, z, distance, 0.2f, step)
        if (is_near(distance, 0.2f)) {
            self->flags &= ~CARRY_PUTTING_DOWN;
        }
        av1_fn_0030bee0(HELD(self), bits_of(position));
    } else if (!(self->flags & CARRY_FREE)) {
        stop(self);
    }
    av1_fn_001e71c8(self->mover);
}
