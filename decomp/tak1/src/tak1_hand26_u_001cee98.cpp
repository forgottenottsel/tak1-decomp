#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define ON_RAIL 2
#define RAIL_SPEED 0x105c

struct Matrix { f32 m[4][4]; };
struct Method { s16 delta; s16 pad; s32 fn; };

struct RailTable { u8 pad00[0x20]; Method nearest; };
struct Rail { u8 pad00[0x14]; s32 table; };

struct Player {
    u8 pad0000[0x40];
    ps2_u128 position;  /* 0x40 */
    Matrix axes;        /* 0x50 */
};

/* The tricks: how the board turns under the player, and the rail it follows. */
struct Spin {
    s32 mode;           /* 0x00 */
    s32 rail;           /* 0x04 */
    f32 tilt[3];        /* 0x08, degrees */
    s32 followed() const { return rail; }
    void follow(s32 kind, s32 which) { mode = kind; rail = which; }
};

struct Board {
    s32 player;         /* 0x0000 */
    u8 pad0004[0xf6c];
    s32 grind_sound;    /* 0x0f70 */
    u8 pad0f74[0x60];
    f32 rail_blend;     /* 0x0fd4, seconds until the board is on the rail */
    f32 rail_place;     /* 0x0fd8 */
    u8 pad0fdc[0x74];
    Spin spin;          /* 0x1050 */
};

extern "C" {
extern void av1_fn_00100690(void *spin, s32 axis, f32 degrees);
extern s32 av1_fn_001c19a0(s32 player, s32 anim, s32 a2, s32 a3, s32 a4, s32 a5);
extern ps2_u128 av1_fn_001c8a38(s32 rail, f32 place);
extern ps2_u128 av1_fn_001c8ad0(s32 rail, f32 place);
extern s32 av1_fn_001c8b88(s32 rail, ps2_u128 velocity, f32 place);
extern f32 av1_fn_001c8c48(const void *velocity, const void *direction, const void *position);
extern void av1_fn_001cd920(const void *self, void *matrix);
extern ps2_u128 av1_fn_001cdeb8(const void *self, s32 a1);
extern void av1_fn_001cfd50(void *self, ps2_u128 direction, ps2_u128 up);
extern s32 av1_fn_00288208(const void *name, s32 source, f32 volume, f32 pitch, void *sound);
extern s32 av1_fn_00288340(s32 sound);
extern f32 av1_fn_0037cbc8(f32 x);
extern f32 av1_g_0042b840;    /* pi */
extern f32 av1_g_0042b844;    /* 2 pi */
extern f32 av1_g_0042b860;    /* degrees to radians */
extern f32 av1_g_0042b864;    /* radians to degrees */
extern u8 av1_g_004261f0[];   /* "wood_grind" */
}

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))

static inline f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline ps2_u128 number(f32 f) { ps2_u128 v; PS2_VU0J_QMTC2(v, f); return v; }
static inline ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static inline ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static inline ps2_u128 negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static inline ps2_u128 scaled(ps2_u128 v, f32 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, number(by)); return r; }
static inline ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(held);
    PS2_VU0J_OPMULA_H(held, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, held);
    return r;
}
/* The dot product, in lane x. */
static inline ps2_u128 dot_lane(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum, products, one;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    return sum;
}
static inline f32 x_of(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 dot(ps2_u128 a, ps2_u128 b) { return x_of(dot_lane(a, b)); }
static inline f32 length_of(ps2_u128 v) { f32 length = dot(v, v); PS2_FPU_SQRT_S(length, length); return length; }
/* The bits of a float. */
static inline s32 bits_of(f32 f) { s32 bits; PS2_FPU_MFC1(bits, f); return bits; }
static inline ps2_u128 normalized(ps2_u128 v) {
    PS2_VU0J_VBC(mul, x, xyzw, v, v, number(1.0f / as_float(bits_of(length_of(v)))));
    return v;
}
/* Another register with the same vector. */
static inline ps2_u128 copied(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V2(move, xyzw, r, v); return r; }
static inline ps2_u128 flat(ps2_u128 v) { PS2_VU0J_SETI_K(y, v, 0.0f); return v; }
static inline f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
static inline f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }
static inline f32 degrees(f32 turn) { return turn * av1_g_0042b864; }
static inline ps2_u128 right_of(const Matrix *axes) { return vector(axes->m[0][0], axes->m[0][1], axes->m[0][2]); }
static inline ps2_u128 up_of(const Matrix *axes) { return vector(axes->m[1][0], axes->m[1][1], axes->m[1][2]); }

/* The same angle between minus and plus half a turn. */
static inline f32 wrapped(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
/* The angle between two vectors, in degrees. */
static inline f32 angle_between(ps2_u128 a, ps2_u128 b) {
    f32 cos = dot(a, b);
    if (cos < -1.0f) cos = -1.0f;
    if (cos > 1.0f) cos = 1.0f;
    return degrees(av1_fn_0037cbc8(cos));
}
static inline ps2_u128 world_up() { return vector(0.0f, 1.0f, 0.0f); }
/* The upward direction at right angles to a rail. */
static inline ps2_u128 up_from(ps2_u128 along) { return cross(cross(along, world_up()), along); }
/* Whether a board with this upward direction hangs under the rail. */
static inline bool is_below(ps2_u128 up, ps2_u128 along) {
    return dot(up, up_from(along)) < cosine(radians(90.0f));
}
static inline f32 rail_nearest(s32 rail, ps2_u128 position) {
    const Method *nearest = &((RailTable *)PS2_PTR(((Rail *)PS2_PTR(rail))->table))->nearest;
    return PS2_CALLFN(f32, (s32, ps2_u128), nearest->fn)(rail + nearest->delta, position);
}

/* Pulls the board onto the rail it jumped at, and starts the grind once it is there. */
extern "C" void func_001CEE98(Board *self, f32 dt) {
    Matrix matrix;
    s32 rail = self->spin.followed();
    f32 place = rail_nearest(rail, PLAYER(self)->position);
    ps2_u128 step;
    ps2_u128 offset = subtract(av1_fn_001c8a38(rail, place), PLAYER(self)->position);
    ps2_u128 velocity = av1_fn_001cdeb8(self, 0);
    step = offset;

    av1_fn_001cd920(self, &matrix);
    if (is_below(up_of(&matrix), av1_fn_001c8ad0(rail, place))) self->spin.follow(0, 0);
    if (av1_fn_001c8b88(rail, velocity, place)) {
        self->spin.follow(0, 0);
        return;
    }
    ps2_u128 direction = av1_fn_001c8ad0(rail, place);
    ps2_u128 up = world_up();
    ps2_u128 position = av1_fn_001c8a38(rail, place);
    if (av1_fn_001c8c48(&velocity, &direction, &position) < 0.0f) direction = negated(direction);
    direction = normalized(direction);

    if (self->rail_blend < 0.0f || dot(step, step) < 0.05f * 0.05f) {
        ps2_u128 forward = av1_fn_001cdeb8(self, 0);
        ps2_u128 facing;
        f32 angle, turn;
        s32 anim;
        forward = flat(forward);
        if (dot(forward, forward) == 0.0f) forward = av1_fn_001cdeb8(self, 0);
        self->spin.follow(ON_RAIL, rail);
        forward = normalized(forward);
        if (!av1_fn_00288340(self->grind_sound)) {
            av1_fn_00288208(av1_g_004261f0, self->player, 1.0f, 0.0f, &self->grind_sound);
        }
        self->rail_place = place;
        facing = right_of(&PLAYER(self)->axes);
        if (dot(forward, direction) < 0.0f) facing = negated(facing);
        facing = flat(facing);
        ps2_u128 along = copied(direction);
        along = flat(along);
        facing = normalized(facing);
        along = normalized(along);
        angle = angle_between(along, facing);
        angle += self->spin.tilt[1];
        angle = degrees(wrapped(radians(-angle)));
        if (angle > -45.0f && angle < 45.0f) {
            anim = 0x1b09;
            turn = 0.0f;
        } else if (angle <= -45.0f && angle > -135.0f) {
            anim = 0x1c09;
            turn = 85.0f;
        } else if (angle >= 45.0f && angle < 135.0f) {
            anim = 0x1d09;
            turn = -85.0f;
        } else {
            anim = 0x1e09;
            turn = 180.0f;
        }
        av1_fn_001cfd50(self, direction, up);
        av1_fn_00100690(&self->spin, 0, 0.0f);
        av1_fn_00100690(&self->spin, 2, 0.0f);
        av1_fn_00100690(&self->spin, 1, turn);
        av1_fn_001c19a0(self->player, anim, 0, 0, 0, 1);
    } else {
        if (self->rail_blend < dt) {
            PLAYER(self)->position = add(PLAYER(self)->position, step);
        } else {
            step = scaled(offset, 1.0f / self->rail_blend);
            PLAYER(self)->position = add(PLAYER(self)->position, scaled(step, dt));
        }
        PLAYER(self)->position = add(PLAYER(self)->position, scaled(scaled(direction, length_of(velocity)), dt));
        self->rail_blend -= dt;
    }
}
