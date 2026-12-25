#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { f32 sine, cosine; } SineCosine;
typedef struct { s32 actor; u8 pad04[0x10]; s32 next; } Node;
typedef struct { u8 pad00[0x2c]; s32 active; } World;
typedef struct { u8 pad00[0xc8]; s32 owner; } Script;
typedef struct { u8 pad00[2]; u16 flags; } Model;

typedef struct {
    u8 pad000[0x108];
    s32 lifted;      /* 0x108 */
    u8 pad10c[0x44];
    s32 pulled;      /* 0x150 */
    u8 pad154[0x1c4];
    s32 action;      /* 0x318 */
    s32 pad31c;
    s32 next_action; /* 0x320 */
} Hands;

typedef struct {
    s32 kind;          /* 0x000 */
    u8 pad004[0xc];
    s32 flags;         /* 0x010 */
    u8 pad014[0x2c];
    ps2_u128 position; /* 0x040 */
    Matrix3 rotation;  /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity; /* 0x080 */
    u8 pad090[0x14];
    s32 model;         /* 0x0a4 */
    u8 pad0a8[0x1ec];
    s32 state;         /* 0x294 */
    u8 pad298[0x530];
    s32 type;          /* 0x7c8 */
    u8 pad7cc[8];
    f32 health;        /* 0x7d4 */
    u8 pad7d8[0x3670];
    s32 hands;         /* 0x3e48 */
} Actor;

enum { ACTION_LIFT = 20, ACTION_PULL = 26, HIDDEN = 1, STATE_GONE = 14, STATE_DEAD = 3 };

extern "C" {
extern f32 av1_g_0043f9bc[];      /* seconds in this frame */
extern f32 av1_g_0042b840;        /* pi */
extern f32 av1_g_0042b844;        /* 2 pi */
extern f32 av1_g_0042b860;        /* radians in a degree */
extern s32 av1_gp_00421f38;       /* the players */
extern s32 av1_g_0042ad84;        /* the world */
extern const s32 av1_g_0042c8a0[2]; /* kinds of actor: the bits and their mask */
extern const s32 av1_g_0042c990[2];
extern s32 av1_g_0042c6b0;
extern s32 av1_fn_002be098(const void *script, s32 stack);
extern f32 av1_fn_002be0f8(const void *script, s32 stack);
extern void av1_fn_002bdfe0(const void *script, s32 stack, f32 value);
extern void av1_fn_002bdf98(const void *script, s32 stack, s32 value);
extern s32 av1_fn_00136bf8(s32 players, ps2_u128 position, f32 *distance);
extern s32 av1_fn_001847c0(const void *actor);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
void func_00171AA8(Script *script, s32 stack);
}

#define WORLD ((const World *)PS2_PTR(av1_g_0042ad84))
#define NODE(address) ((const Node *)PS2_PTR(address))
#define HANDS(actor) ((const Hands *)PS2_PTR((actor)->hands))

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 number(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, number(by)); return r; }
/* The length of a vector seen from above. */
static __inline__ ps2_u128 flat_length(ps2_u128 v) {
    ps2_u128 squares, length;
    f32 sum;
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_VBC(add, z, x, squares, squares, squares);
    PS2_VU0J_QMFC2(sum, squares);
    PS2_FPU_SQRT_S(sum, sum);
    PS2_FPU_MFC1_Q(length, sum);
    return length;
}

/* A direction in the world. */
class Direction {
public:
    ps2_u128 lanes;
    Direction(ps2_u128 v) : lanes(v) {}
    f32 y() const { return lane_y(lanes); }
    /* Its length seen from above. */
    f32 across() const { return lane_x(flat_length(lanes)); }
};
/* The angle within -pi to pi; one far out of range becomes 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
/* Signed shortest turn from `angle` to `goal`. The two wrapped inputs are not used, only the wrapped difference. */
static __inline__ f32 angle_between(f32 goal, f32 angle) {
    f32 turn;
    wrap_angle(goal);
    turn = goal - angle;
    wrap_angle(angle);
    return wrap_angle(turn);
}
/* `turn` limited to one step either way. */
static __inline__ f32 limit_turn(f32 turn, f32 step) {
    f32 size;
    PS2_FPU_ABS_S(size, turn);
    if (size < step) step = size;
    if (turn < 0.0f) step = -step;
    return step;
}
/* The turn from `angle` to `goal`, not wrapped. The two wrapped inputs are not used. */
static __inline__ f32 difference(f32 goal, f32 angle) {
    wrap_angle(goal);
    wrap_angle(angle);
    return goal - angle;
}
/* Moves a value toward 0 by one step. */
static __inline__ void approach_zero(f32 *value, f32 step) {
    if (*value > 0.0f) {
        *value -= step;
        if (*value < 0.0f) *value = 0.0f;
    } else if (*value < 0.0f) {
        *value += step;
        if (*value > 0.0f) *value = 0.0f;
    }
}
/* `value` kept within `most` either way. */
static __inline__ f32 limit(f32 value, f32 most) {
    f32 size;
    PS2_FPU_ABS_S(size, value);
    if (size > most) {
        if (value > 0.0f) return most;
        return -most;
    }
    return value;
}

/* VU0 micro program at 0xd0: sine and cosine of an angle. */
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }
static __inline__ void set_rotation_x(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;
}
static __inline__ const Matrix3 *set_rotation_y(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;
    return r;
}
/* out = a * b */
static __inline__ void multiply(Matrix3 *out, const Matrix3 *a, const Matrix3 *b) {
    out->m[0][0] = a->m[0][0] * b->m[0][0] + a->m[0][1] * b->m[1][0] + a->m[0][2] * b->m[2][0];
    out->m[0][1] = a->m[0][0] * b->m[0][1] + a->m[0][1] * b->m[1][1] + a->m[0][2] * b->m[2][1];
    out->m[0][2] = a->m[0][0] * b->m[0][2] + a->m[0][1] * b->m[1][2] + a->m[0][2] * b->m[2][2];
    out->m[1][0] = a->m[1][0] * b->m[0][0] + a->m[1][1] * b->m[1][0] + a->m[1][2] * b->m[2][0];
    out->m[1][1] = a->m[1][0] * b->m[0][1] + a->m[1][1] * b->m[1][1] + a->m[1][2] * b->m[2][1];
    out->m[1][2] = a->m[1][0] * b->m[0][2] + a->m[1][1] * b->m[1][2] + a->m[1][2] * b->m[2][2];
    out->m[2][0] = a->m[2][0] * b->m[0][0] + a->m[2][1] * b->m[1][0] + a->m[2][2] * b->m[2][0];
    out->m[2][1] = a->m[2][0] * b->m[0][1] + a->m[2][1] * b->m[1][1] + a->m[2][2] * b->m[2][1];
    out->m[2][2] = a->m[2][0] * b->m[0][2] + a->m[2][1] * b->m[1][2] + a->m[2][2] * b->m[2][2];
}
static __inline__ void copy(Matrix3 *to, const Matrix3 *from) {
    to->m[0][0] = from->m[0][0]; to->m[0][1] = from->m[0][1]; to->m[0][2] = from->m[0][2];
    to->m[1][0] = from->m[1][0]; to->m[1][1] = from->m[1][1]; to->m[1][2] = from->m[1][2];
    to->m[2][0] = from->m[2][0]; to->m[2][1] = from->m[2][1]; to->m[2][2] = from->m[2][2];
}
/* m = m * by */
static __inline__ void multiply_by(Matrix3 *m, const Matrix3 *by) {
    Matrix3 product;
    multiply(&product, m, by);
    copy(m, &product);
}
static __inline__ void rotate_y(Matrix3 *m, f32 angle) {
    Matrix3 turn;
    multiply_by(m, set_rotation_y(&turn, angle));
}

static __inline__ s32 list_next(const s32 *first, s32 node) {
    if (node != 0) return NODE(node)->next;
    return *first;
}
static __inline__ const s32 *breakable(void) { return av1_g_0042c8a0; }
static __inline__ const s32 *stunnable(void) { return av1_g_0042c990; }
static __inline__ s32 is_kind(const Actor *actor, const s32 *kind) { return (actor->kind & kind[1]) == kind[0]; }
static __inline__ s32 is_hidden(const Actor *actor) { return ((const Model *)PS2_PTR(actor->model))->flags & HIDDEN; }
static __inline__ bool is_now(const Hands *hands, s32 action) { return hands->action == action; }
static __inline__ bool is_next(const Hands *hands, s32 action) { return hands->next_action == action; }
static __inline__ bool has_lifted(const Hands *hands) { return hands->lifted != 0; }
static __inline__ bool has_pulled(const Hands *hands) { return hands->pulled != 0; }
static __inline__ bool is_lifting(const Hands *hands) { return is_now(hands, ACTION_LIFT) || is_next(hands, ACTION_LIFT) || has_lifted(hands); }
static __inline__ bool is_pulling(const Hands *hands) { return is_now(hands, ACTION_PULL) || is_next(hands, ACTION_PULL) || has_pulled(hands); }
static __inline__ bool is_dead(const Actor *actor) { return actor->state >= STATE_DEAD; }

/* Makes a stunnable actor the target when it can be aimed at; returns whether it did. */
static __inline__ s32 aim_at(const Actor *actor, s32 only_large, f32 away, f32 &nearest, const Actor *&target) {
    s32 found = 0;
    if (is_kind(actor, stunnable()) && av1_fn_001847c0(actor) != STATE_GONE && actor->health > 0.0f
        && (!only_large || actor->type >= 3) && !is_hidden(actor)) {
        nearest = away;
        target = actor;
        found = 1;
    }
    return found;
}

/* Script op: turns its owner toward a target, at once or by a step, and pushes the new heading, pitch and target.
 * With `search` set the nearest actor within 6 that can be aimed at becomes the target. */
void func_00171AA8(Script *script, s32 stack) {
    f32 distance;
    ps2_u128 offset;
    s32 at_once = av1_fn_002be098(script, stack) != 0;
    s32 search = av1_fn_002be098(script, stack) != 0;
    f32 heading = av1_fn_002be0f8(script, stack);
    f32 pitch = av1_fn_002be0f8(script, stack);
    const Actor *target = (const Actor *)PS2_PTR(av1_fn_002be098(script, stack));
    s32 only_large = av1_fn_002be098(script, stack);
    Actor *self = (Actor *)PS2_PTR(script->owner);
    f32 seconds = av1_g_0043f9bc[0];

    if (search) {
        f32 nearest = 1e8f;
        target = 0;
        const Actor *player = (const Actor *)PS2_PTR(av1_fn_00136bf8(av1_gp_00421f38, self->position, &distance));
        s32 node = WORLD->active;
        while (node != 0) {
            const Actor *actor = (const Actor *)PS2_PTR(NODE(node)->actor);
            node = list_next(&WORLD->active, node);
            if ((is_kind(actor, breakable()) && !only_large) || (actor->flags & av1_g_0042c6b0)) {
                ps2_u128 place = actor->position;
                offset = subtract(self->position, place);
                f32 away = lane_x(flat_length(offset));
                if (away < nearest && away < 6.0f) {
                    if (aim_at(actor, only_large, away, nearest, target)) continue;
                    if (!is_kind(actor, breakable())) {
                        if (actor != player || is_dead(actor)) continue;
                        if (is_pulling(HANDS(actor))) continue;
                        if (is_lifting(HANDS(player))) continue;
                    }
                    if (is_hidden(actor)) continue;
                    target = actor;
                    nearest = lane_x(flat_length(offset));
                }
            }
        }
    }
    if (target != 0) {
        offset = add(target->position, scaled(target->velocity, 0.4f));
        offset = subtract(offset, self->position);
        f32 goal = av1_fn_0037cdc8(lane_x(offset), lane_z(offset));
        heading += limit_turn(angle_between(goal, heading), av1_g_0042b844 * seconds);
        if (at_once) heading = goal;
        Direction way(offset);
        f32 slope = av1_fn_0037cdc8(way.y(), way.across());
        f32 left = difference(slope, pitch);
        wrap_angle(left);
        approach_zero(&left, av1_g_0042b844 * seconds);
        if (at_once) pitch = slope;
        else pitch = slope - left;
        pitch = limit(pitch, av1_g_0042b860 * 88.0f);
        set_rotation_x(&self->rotation, -pitch);
        rotate_y(&self->rotation, heading);
    }
    av1_fn_002bdfe0(script, stack, heading);
    av1_fn_002bdfe0(script, stack, pitch);
    av1_fn_002bdf98(script, stack, PS2_ADDR(target));
}
