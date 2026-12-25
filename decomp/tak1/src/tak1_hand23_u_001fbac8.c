#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x14];
    s32 flags;            /* 0x014 */
    u8 pad_018[0x28];
    ps2_u128 position;    /* 0x040 */
    u8 pad_050[0x30];
    ps2_u128 velocity;    /* 0x080 */
    u8 pad_090[0x2f4];
    f32 heading;          /* 0x384 */
    u8 pad_388[0x48];
    ps2_u128 push;        /* 0x3d0 */
} Actor;
typedef struct {
    u8 pad_000[0x230];
    ps2_u128 position;    /* 0x230 */
    f32 heading;          /* 0x240 */
    f32 time_left;        /* 0x244 */
} Place;
typedef struct {
    s32 actor;            /* 0x000: Actor */
    u8 pad_004[0x104];
    u8 is_busy;           /* 0x108 */
    u8 pad_109[0x23];
    s32 place;            /* 0x12c: Place */
} Mover;
typedef struct { u8 pad_00[0x1c]; f32 frame; } Clock;

#define ACTOR(self) ((Actor *)PS2_PTR((self)->actor))
#define PLACE(self) ((Place *)PS2_PTR((self)->place))
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

enum { STEP_START, STEP_TURN, STEP_STAND, STEP_DONE };

/* pi */
extern const f32 av1_g_0042b840;
/* 2 pi */
extern const f32 av1_g_0042b844;
extern s32 av1_g_0042c670;
extern s32 av1_g_0042c6c8;
/* Clock */
extern u8 av1_g_0043f9a0[];
extern void av1_fn_001be168(s32 actor, s32 step, s32 layer);
extern s32 av1_fn_001be198(s32 actor);
extern s32 av1_fn_001c19a0(s32 actor, s32 animation, s32 is_looped, s32 is_blended, s32 start, s32 layer);

static __inline__ f32 magnitude(f32 value) { f32 r; PS2_FPU_ABS_S(r, value); return r; }
static __inline__ ps2_u128 none(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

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

/* The short way round from one heading to another. */
static __inline__ f32 short_way(f32 heading, f32 goal) {
    (void)wrap_angle(goal); /* these two results are not used */
    (void)wrap_angle(heading);
    return wrap_angle(goal - heading);
}
/* The change, or as much of it as one step allows. */
static __inline__ f32 limited(f32 change, f32 step) {
    f32 size = magnitude(change);
    if (size < step) {
        step = size;
    }
    if (change < 0.0f) {
        step = -step;
    }
    return step;
}

/* Moves a number toward a goal, by one step at most. */
static __inline__ void approach(f32 *value, f32 goal, f32 step) {
    if (*value > goal) {
        *value -= step;
        if (*value < goal) {
            *value = goal;
        }
    } else if (*value < goal) {
        *value += step;
        if (*value > goal) {
            *value = goal;
        }
    }
}

static __inline__ ps2_u128 difference(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ void add(ps2_u128 *v, ps2_u128 by) { PS2_VU0J_V3(add, xyzw, *v, *v, by); }
static __inline__ void scale(ps2_u128 *v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

/* Moves a point a part of the way to another. */
static __inline__ void move_toward(ps2_u128 *point, ps2_u128 goal, f32 part) {
    ps2_u128 way = difference(goal, *point);
    scale(&way, part);
    add(point, way);
}

/* Slides an actor to its place while it turns to face the right way, then lets it stand there. */
void func_001FBAC8(Mover *self, s32 start) {
    f32 heading = ACTOR(self)->heading;
    f32 goal = PLACE(self)->heading;
    s32 step = av1_fn_001be198(self->actor);
    f32 turn;

    switch (step) {
    case STEP_START:
        ACTOR(self)->flags = av1_g_0042c670;
        step = STEP_TURN;
        PLACE(self)->time_left = 2.3f;
        ACTOR(self)->velocity = none();
        break;
    case STEP_TURN:
        turn = short_way(heading, goal);
        heading += limited(turn, av1_g_0042b840 * CLOCK->frame);
        ACTOR(self)->heading = heading;
        move_toward(&ACTOR(self)->position, PLACE(self)->position, 2.0f * CLOCK->frame);
        approach(&PLACE(self)->time_left, 0.0f, CLOCK->frame);
        if (PLACE(self)->time_left == 0.0f) {
            step++;
            ACTOR(self)->position = PLACE(self)->position;
        }
        break;
    case STEP_STAND:
        step = STEP_DONE;
        ACTOR(self)->flags = av1_g_0042c6c8;
        self->is_busy = 0;
        ACTOR(self)->push = none();
        av1_fn_001c19a0(self->actor, 0x100, 1, 1, start, 1);
        break;
    }
    av1_fn_001be168(self->actor, step, start);
}
