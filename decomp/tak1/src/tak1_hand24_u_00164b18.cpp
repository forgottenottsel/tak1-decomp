/* Script: what is about to hit an object. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_g_0042b840;    /* pi */
extern f32 av1_g_0042b844;    /* two pi */
extern f32 av1_g_0042b860;    /* one degree */
extern s32 av1_g_0042c860[2]; /* class id and mask */
extern u8 av1_g_0042ce90[8];  /* gravity vector */
extern s32 av1_fn_00151690(void *state, s32 number);
extern void av1_fn_002bdf98(void *script, s32 ctx, s32 value);
extern void av1_fn_002bdfe0(void *script, s32 ctx, f32 value);
extern s32 av1_fn_002be098(void *script, s32 ctx);
extern s32 av1_fn_002d1b80(f32 y0, f32 y1, f32 speed, f32 gravity);
extern f32 av1_fn_002d1bd0(f32 y0, f32 speed, f32 gravity, f32 time);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
}

typedef struct { u8 pad_00[0xa]; s16 is_blocked; } Ground;
typedef struct { u8 pad_00[0xf0]; s32 ground; } Mover;
typedef struct {
    s32 flags;
    u8 pad_04[0x2c];
    s32 vtable;
    u8 pad_34[0xc];
    ps2_u128 position;
    u8 pad_50[0x30];
    ps2_u128 velocity;
    u8 pad_90[0x14];
    s32 mover;
    u8 pad_a8[0x37c];
    s32 model; /* 0x424 */
    u8 pad_428[0x228];
    u8 state[4]; /* 0x650 */
} Body;
typedef struct { u8 pad_00[0xc8]; s32 self; } Script;
typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct { u8 pad_00[0x148]; Method forward; } BodyVtbl;
typedef struct { s32 kind; } Kind;
typedef struct { s32 kind; } Model;

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2(f, q); return f; }
static __inline__ f32 vu_x(ps2_u128 q) { f32 f; PS2_VU0J_QMFC2(f, q); return f; }
static __inline__ ps2_u128 splat_x(f32 f) { ps2_u128 v; PS2_VU0J_QMTC2(v, f); return v; }

static __inline__ ps2_u128 to_gpr(ps2_u128 v) { ps2_u128 q; PS2_VU0J_QMFC2(q, v); return q; }

static __inline__ ps2_u128 sub(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_V3(sub, xyzw, b, a, b);
    return b;
}

/* x * x + z * z. */
static __inline__ f32 ground_length2(ps2_u128 v) {
    ps2_u128 d;
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    return vu_x(d);
}

static __inline__ f32 square_root(f32 f) { f32 r; PS2_FPU_SQRT_S(r, f); return r; }

/* Length on the ground, as float bits. */
static __inline__ s32 ground_length_bits(ps2_u128 v) {
    s32 bits;
    PS2_FPU_MFC1(bits, square_root(ground_length2(v)));
    return bits;
}

/* A height plus the y lane of v. */
static __inline__ f32 plus_y(f32 height, ps2_u128 v) {
    ps2_u128 r = splat_x(height);
    PS2_VU0J_VBC(add, y, x, r, r, v);
    return vu_x(r);
}

/* How far to turn from b to a, within -pi..pi; a wild value counts as zero. */
static __inline__ f32 turn(f32 a, f32 b) {
    f32 d = a - b;
    if (1000.0f < d || d < -1000.0f) d = 0.0f;
    while (d < -av1_g_0042b840) d += av1_g_0042b844;
    while (av1_g_0042b840 < d) d -= av1_g_0042b844;
    return d;
}

static __inline__ f32 absolute(f32 x) { PS2_FPU_ABS_S(x, x); return x; }

static __inline__ s32 is_class(const Body *body, const s32 *kind) { return (body->flags & kind[1]) == kind[0]; }

static __inline__ bool is_at_most(f32 a, f32 b) { return a <= b; }

/* True when a height is within 2 units above a point. */
static __inline__ bool is_between(f32 height, ps2_u128 point) {
    return lane_y(point) <= height && height <= plus_y(2.0f, point);
}

/* The way the object looks. */
static __inline__ ps2_u128 body_forward(const Body *body) {
    const Method *method = &((const BodyVtbl *)PS2_PTR(body->vtable))->forward;
    return PS2_CALLFN(ps2_u128, (const void *), method->fn)((const u8 *)body + method->delta);
}

/* What sort of thing it is. */
static __inline__ s32 kind_of(const Body *body) {
    const Model *model = (const Model *)PS2_PTR(body->model);
    return ((const Kind *)PS2_PTR(model->kind))->kind;
}

/* Script function: tells whether something thrown at the object will hit it: what it is, which reaction to play (low or
 * high) and in how much time. */
extern "C" void func_00164B18(Script *script, s32 ctx) {
    s32 is_hit = 0;
    const Body *owner = (const Body *)PS2_PTR(av1_fn_002be098(script, ctx));
    const Body *thrown = (const Body *)PS2_PTR(av1_fn_002be098(script, ctx));
    Body *self = (Body *)PS2_PTR(script->self);
    s32 reaction;
    f32 time;

#if !defined(__mips__)
    reaction = 0; /* retail leaves both unset */
    time = 0.0f;
#endif
    switch (kind_of(thrown)) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 12:
    case 21:
        is_hit = 1;
        break;
    }
    if (!is_class(owner, av1_g_0042c860)) is_hit = 0;
    if (((const Ground *)PS2_PTR(((const Mover *)PS2_PTR(self->mover))->ground))->is_blocked) is_hit = 0;
    if (av1_fn_00151690(self->state, 1)) is_hit = 0;
    if (is_hit) {
        ps2_u128 way = sub(self->position, thrown->position);
        f32 distance2 = ground_length2(way);
        is_hit = 0;
        if (distance2 < 2500.0f) {
            f32 z = lane_z(way);
            f32 to_self = av1_fn_0037cdc8(vu_x(way), z);
            f32 x = lane_x(body_forward(thrown));
            f32 flight = av1_fn_0037cdc8(x, lane_z(body_forward(thrown)));
            if (absolute(turn(flight, to_self)) < av1_g_0042b860 * 10.0f) {
                if (av1_fn_002d1b80(lane_y(thrown->position), lane_y(self->position), lane_y(thrown->velocity),
                                    lane_y(*(const ps2_u128 *)(const void *)av1_g_0042ce90))) {
                    f32 height;
                    f32 speed;
                    PS2_FPU_MTC1(speed, ground_length_bits(thrown->velocity));
                    time = square_root(distance2) / speed;
                    height = av1_fn_002d1bd0(lane_y(thrown->position), lane_y(thrown->velocity),
                                             lane_y(*(const ps2_u128 *)(const void *)av1_g_0042ce90), time);
                    if (is_between(height, self->position)) {
                        is_hit = 1;
                        if (is_at_most(height, plus_y(0.5f, self->position))) {
                            reaction = 0x800;
                            time -= 0.5f;
                        } else {
                            reaction = 0x900;
                            time -= 1.0f;
                        }
                    }
                }
            }
        }
    }
    if (is_hit) {
        av1_fn_002bdf98(script, ctx, thrown->model);
        av1_fn_002bdf98(script, ctx, reaction);
        av1_fn_002bdfe0(script, ctx, time);
    } else {
        av1_fn_002bdf98(script, ctx, 0);
        av1_fn_002bdf98(script, ctx, 0);
        av1_fn_002bdfe0(script, ctx, 0.0f);
    }
}
