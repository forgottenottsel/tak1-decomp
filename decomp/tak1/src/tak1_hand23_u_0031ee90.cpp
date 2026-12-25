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

/* Steps of a walk to a place. */
enum { WALK_START, WALK_TURN, WALK_GO, WALK_FOLLOW, WALK_ARRIVE, WALK_STOP };
/* What the walk's update answers. */
enum { WALK_ON, WALK_STOPPED, WALK_REACHED, WALK_BLOCKED };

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
    u8 pad_64[0x1c];
    bool turn_moving;      /* 0x80 */
    bool stop_at_goal;     /* 0x81 */
    bool snap_to_radius;   /* 0x82 */
    u8 pad_83[2];
    bool use_target;       /* 0x85 */
    u8 pad_86;
    bool keep_going;       /* 0x87 */
} Walk;

typedef struct { s16 delta; s16 index; s32 fn; } VirtualEntry;
typedef struct { u8 pad_000[0x1c0]; VirtualEntry walk_to; } ActorTable;

#define ACTOR(walk) ((Actor *)PS2_PTR((walk)->actor))

extern "C" {
extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* 2 pi */
extern const f32 av1_g_0042b848; /* half pi */
extern const f32 av1_g_0042b860; /* the radians in a degree */
extern u8 av1_g_700023c0[];      /* the zero vector, kept in the scratchpad */
extern void av1_fn_0031f720(void *self);
extern s32 av1_fn_00320a70(void *self); /* is the way blocked? */
extern void av1_fn_0030c308(void *actor, s32 moving);
extern void av1_fn_0032efb0(void *actor);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_00328578(void *actor, f32 angle);
extern void av1_fn_003293c0(void *actor, f32 angle, f32 speed, f32 delay, f32 min_seconds);
extern void av1_fn_00311710(void *actor, f32 speed);
extern void av1_fn_002dccf0(void *actor, u16 animation, s32 a2, s32 a3, s32 t0);
s32 func_0031EE90(Walk *self);
}

#define ORIGIN (*(const ps2_u128 *)(const void *)av1_g_700023c0)

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 minus_x(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, x, x, d, a, b); PS2_MMI_W0_F(r, d); return r; }
static __inline__ f32 minus_z(ps2_u128 a, ps2_u128 b) { f32 r; ps2_u128 d; PS2_VU0J_VBC(sub, z, z, d, a, b); PS2_MMI_PEXTUW_Z_W2_NV(r, d); return r; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
/* x * x + z * z */
static __inline__ f32 flat_square(ps2_u128 v) {
    f32 r;
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_VBC(add, z, x, v, v, v);
    PS2_VU0J_QMFC2(r, v);
    return r;
}
static __inline__ f32 magnitude(f32 v) { f32 r; PS2_FPU_ABS_S(r, v); return r; }
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
/* Sine and cosine of an angle about y: its direction in x and z. */
static __inline__ void sine_cosine(f32 angle, f32 *x, f32 *z) { PS2_VU0J_MICRO2(*x, *z, 0xd0, angle); }
/* v moved back along x, or along z, by a distance; the result is in lane x. */
static __inline__ ps2_u128 x_minus(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(sub, x, x, v, v, k);
    return v;
}
static __inline__ ps2_u128 z_minus(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(sub, x, z, v, v, k);
    PS2_VU0J_VBC_VF0(add, z, x, v, v);
    return v;
}
static __inline__ ps2_u128 with_x(ps2_u128 v, ps2_u128 x) { PS2_VU0J_VBCK_VF0(add, x, x, v, x); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, ps2_u128 z) { PS2_VU0J_VBCK_VF0(add, x, z, v, z); return v; }

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ bool is_turning(const Actor *actor) { return actor->turning_x || actor->turning_y || actor->turning_z; }
static __inline__ bool is_within(ps2_u128 a, ps2_u128 b, f32 radius) { return flat_square(sub(a, b)) < radius * radius; }
static __inline__ f32 angle_to_place(const Walk *self) {
    return av1_fn_0037cdc8(minus_x(self->place.v, ACTOR(self)->position.v), minus_z(self->place.v, ACTOR(self)->position.v));
}
static __inline__ f32 distance_to(const Walk *self, ps2_u128 goal) { return flat_square(sub(ACTOR(self)->position.v, goal)); }
/* Flat distance, squared, from the actor to where it is going. */
static __inline__ f32 distance_to_goal(const Walk *self) {
    if (self->use_target) {
        if (self->target != 0) return distance_to(self, ((const Actor *)PS2_PTR(self->target))->position.v);
        if (self->target_point != 0) return distance_to(self, ((const Vector *)PS2_PTR(self->target_point))->v);
        return distance_to(self, self->goal.v);
    }
    return distance_to(self, self->place.v);
}
static __inline__ void walk_to(Actor *actor, const Vector *place) {
    const VirtualEntry *entry = &((const ActorTable *)PS2_PTR(actor->table))->walk_to;
    PS2_CALLFN(void, (void *, const void *, f32), entry->fn)((u8 *)actor + entry->delta, place, 0.0f);
}

/* One step of a walk to a place: turns to it, goes there, and tells whether it stopped, arrived or got blocked. */
s32 func_0031EE90(Walk *self) {
    f32 angle;

    av1_fn_0031f720(self);
    if (flat_square(ACTOR(self)->velocity) != 0.0f && av1_fn_00320a70(self)) {
        av1_fn_0030c308(ACTOR(self), 0);
        av1_fn_0032efb0(ACTOR(self));
        return WALK_BLOCKED;
    }
    if (self->radius_squared != 0.0f) {
        f32 distance = distance_to_goal(self);

        if (distance <= self->radius_squared) {
            if (self->snap_to_radius && distance < self->radius_squared) {
                f32 x = minus_x(self->place.v, ACTOR(self)->position.v);
                f32 z = minus_z(self->place.v, ACTOR(self)->position.v);

                /* the offset becomes a unit direction */
                sine_cosine(av1_fn_0037cdc8(x, z), &x, &z);
                ACTOR(self)->position.v = with_x(ACTOR(self)->position.v, x_minus(self->place.v, x * self->radius));
                ACTOR(self)->position.v = with_z(ACTOR(self)->position.v, z_minus(self->place.v, z * self->radius));
            }
            if (self->stop_at_goal) {
                av1_fn_0030c308(ACTOR(self), 0);
                av1_fn_0032efb0(ACTOR(self));
            }
            return WALK_REACHED;
        }
    }
    switch (self->state) {
    case WALK_START:
        angle = angle_to_place(self);
        if (magnitude(wrap_angle(angle - lane_y(ACTOR(self)->rotation))) < av1_g_0042b860 * 5.0f) {
            av1_fn_00328578(ACTOR(self), angle);
            av1_fn_0032efb0(ACTOR(self));
            self->state = WALK_GO;
        } else {
            s32 animation;

            ACTOR(self)->velocity = ORIGIN;
            av1_fn_003293c0(ACTOR(self), angle, self->turn_speed, 0.0f, 0.0f);
            animation = self->right_animation;
            if (lane_y(ACTOR(self)->turn_speed) > 0.0f) animation = self->left_animation;
            if (animation != -1) av1_fn_002dccf0(ACTOR(self), animation, 1, 0, 0);
            if (self->turn_moving) {
                self->state = WALK_GO;
                av1_fn_00311710(ACTOR(self), ACTOR(self)->speed);
                self->speed = ACTOR(self)->speed;
            } else {
                self->state = WALK_TURN;
            }
        }
        break;
    case WALK_TURN:
        if (!is_turning(ACTOR(self))) self->state = WALK_GO;
        break;
    case WALK_GO:
        if (is_turning(ACTOR(self))) {
            av1_fn_00311710(ACTOR(self), ACTOR(self)->speed);
            self->speed = ACTOR(self)->speed;
            self->state = WALK_FOLLOW;
        } else {
            walk_to(ACTOR(self), &self->place);
            self->speed = ACTOR(self)->speed;
            self->state = WALK_ARRIVE;
        }
        if (self->go_animation != -1) av1_fn_002dccf0(ACTOR(self), self->go_animation, 1, 0, 0);
        break;
    case WALK_FOLLOW:
        angle = angle_to_place(self);
        if (magnitude(wrap_angle(angle - lane_y(ACTOR(self)->rotation))) < av1_g_0042b860 * 5.0f) {
            av1_fn_00328578(ACTOR(self), angle);
            av1_fn_0032efb0(ACTOR(self));
        } else if (self->keep_going) {
            av1_fn_003293c0(ACTOR(self), angle, self->turn_speed, 0.0f, 0.0f);
        } else {
            f32 circle = ACTOR(self)->speed / self->turn_speed; /* radius of the circle it walks while turning */

            if (flat_square(sub(ACTOR(self)->position.v, self->place.v)) < circle * (4.0f * circle)) {
                f32 side = lane_y(ACTOR(self)->rotation);

                if (lane_y(ACTOR(self)->turn_speed) > 0.0f) {
                    side += av1_g_0042b848;
                } else {
                    side -= av1_g_0042b848;
                }
                if (is_within(add(ACTOR(self)->position.v, vector(sine(side) * circle, 0.0f, cosine(side) * circle)), self->place.v, circle)) {
                    /* It would circle around the place for ever. */
                    ACTOR(self)->velocity = ORIGIN;
                    self->state = WALK_START;
                    self->turn_moving = false;
                    return WALK_ON;
                }
            }
            av1_fn_003293c0(ACTOR(self), angle, self->turn_speed, 0.0f, 0.0f);
        }
        if (is_turning(ACTOR(self))) {
            av1_fn_00311710(ACTOR(self), ACTOR(self)->speed);
            self->speed = ACTOR(self)->speed;
        } else {
            walk_to(ACTOR(self), &self->place);
            self->speed = ACTOR(self)->speed;
            self->state = WALK_ARRIVE;
        }
        break;
    case WALK_ARRIVE:
        if (self->keep_going) {
            self->state = WALK_FOLLOW;
        } else if (!ACTOR(self)->busy) {
            ACTOR(self)->velocity = ORIGIN;
            av1_fn_0032efb0(ACTOR(self));
            return WALK_STOPPED;
        }
        break;
    case WALK_STOP:
        ACTOR(self)->velocity = ORIGIN;
        av1_fn_0032efb0(ACTOR(self));
        return WALK_STOPPED;
    }
    if (flat_square(ACTOR(self)->velocity) != 0.0f && av1_fn_00320a70(self)) {
        av1_fn_0030c308(ACTOR(self), 0);
        av1_fn_0032efb0(ACTOR(self));
        return WALK_BLOCKED;
    }
    return WALK_ON;
}
