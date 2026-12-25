#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */
extern s32 av1_fn_002eeab8(void *self);
extern void av1_fn_0030c308(void *self, s32 on_curve);
extern s32 av1_fn_00331bd8(const void *axes, void *angles);
extern void av1_fn_00333a40(const void *matrix, void *quaternion);
void func_0030C580(void *mover, f32 dt);
}

typedef struct { ps2_u128 q; } Vector;
typedef struct { s16 offset; s16 pad; s32 fn; } VEntry;
typedef struct { f32 m[3][3]; } Axes;
typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } __attribute__((aligned(16))) Matrix;
typedef struct OPENTAK_MAY_ALIAS { f32 x, y, z, w; } __attribute__((aligned(16))) Quaternion;

typedef struct {
    u8 pad000[0x198];
    VEntry turns_with_animation; /* 0x198 */
    u8 pad1a0[0x10];
    VEntry is_held;              /* 0x1b0 */
} MoverTable;

typedef struct {
    u8 pad00[0x18];
    VEntry advance;              /* 0x18 */
} AnimationTable;

/* Moves a position along with the animation of the model. */
typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;           /* 0x40 */
    Quaternion turn;             /* 0x50 */
    u8 pad60[0x1c];
    s32 table;                   /* 0x7c: AnimationTable */
} AnimationMotion;

enum { CURVE_X = 1, CURVE_Y = 2, CURVE_Z = 4 };
enum { CURVE_LINE = 0, CURVE_HERMITE = 1 };

/* A way from one position to another, for some of the three axes. */
typedef struct {
    ps2_u128 from;               /* 0x00 */
    ps2_u128 to;                 /* 0x10 */
    ps2_u128 from_velocity;      /* 0x20 */
    ps2_u128 to_velocity;        /* 0x30 */
    s32 axes;                    /* 0x40 */
    s32 kind;                    /* 0x44 */
    f32 time;                    /* 0x48 */
    f32 last_time;               /* 0x4c */
    f32 duration;                /* 0x50 */
} Curve;

typedef struct {
    u8 pad000[0x30];
    s32 table;                   /* 0x030: MoverTable */
    u8 pad034[0xc];
    ps2_u128 position;           /* 0x040 */
    Axes axes;                   /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;           /* 0x080 */
    ps2_u128 spin;               /* 0x090 */
    u8 pad0a0[0x220];
    ps2_u128 angles;             /* 0x2c0 */
    u8 pad2d0[0x90];
    Axes old_axes;               /* 0x360 */
    u8 pad384[0xa0];
    s32 carrier;                 /* 0x424: Mover it stands on */
    u8 pad428[8];
    ps2_u128 carried_at;         /* 0x430: its place on the carrier */
    u8 pad440[4];
    s32 rider;                   /* 0x444 */
    u8 pad448[0x58];
    AnimationMotion animation;   /* 0x4a0 */
    u8 is_animated;              /* 0x520 */
    u8 pad521[2];
    u8 is_on_curve;              /* 0x523 */
    u8 pad524[0xc];
    ps2_u128 old_position;       /* 0x530 */
    u8 pad540[0x10];
    s32 curve;                   /* 0x550: Curve */
} Mover;

#define CURVE(self) ((Curve *)PS2_PTR((self)->curve))
#define TABLE(self) ((const MoverTable *)PS2_PTR((self)->table))

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 plus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
/* The way from one position to another */
static __inline__ ps2_u128 way(ps2_u128 from, ps2_u128 to) { return minus(to, from); }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 with_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 with_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ ps2_u128 with_x_of(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, x, x, v, from); return v; }
static __inline__ ps2_u128 with_y_of(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, y, y, v, from); return v; }
static __inline__ ps2_u128 with_z_of(ps2_u128 v, ps2_u128 from) { PS2_VU0J_VBCK_VF0(add, z, z, v, from); return v; }
static __inline__ ps2_u128 minus_x(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, x, x, r, a, b); return r; }
static __inline__ ps2_u128 minus_y(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, y, y, r, a, b); return r; }
static __inline__ ps2_u128 minus_z(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, z, z, r, a, b); return r; }
static __inline__ ps2_u128 number(f32 x) { ps2_u128 q; PS2_FPU_MFC1_Q(q, x); return q; }
static __inline__ ps2_u128 over(ps2_u128 v, ps2_u128 by) { return scaled(v, 1.0f / lane_x(by)); }
static __inline__ ps2_u128 rotated(ps2_u128 v, const Axes *a) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vector(x * a->m[0][0] + y * a->m[1][0] + z * a->m[2][0], x * a->m[0][1] + y * a->m[1][1] + z * a->m[2][1],
                  x * a->m[0][2] + y * a->m[1][2] + z * a->m[2][2]);
}

/* Length of the first three lanes */
static __inline__ ps2_u128 vec_length(ps2_u128 v) {
    ps2_u128 squares, one, sum;
    f32 length;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    return number(length);
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when a / b could overflow, or b is zero or denormal. */
static __inline__ bool division_overflows(f32 a, f32 b) {
    u32 e = exponent(b);
    if (e != 0) return !(exponent(a) < e + 0x7f);
    return true;
}
static __inline__ bool nearly_zero(f32 x) { f32 size; PS2_FPU_ABS_S(size, x); return size < 1e-7f; }
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    PS2_FPU_MAX_S(x, x, low);
    PS2_FPU_MIN_S(x, x, high);
    return x;
}

static __inline__ void copy_quaternion(Quaternion *to, const Quaternion *from) {
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}
static __inline__ void copy_axes(Axes *to, const Axes *from) {
    f32 a = from->m[0][0], b = from->m[0][1], c = from->m[0][2];
    f32 d = from->m[1][0], e = from->m[1][1], f = from->m[1][2];
    f32 g = from->m[2][0], h = from->m[2][1], i = from->m[2][2];
    to->m[0][0] = a; to->m[0][1] = b; to->m[0][2] = c;
    to->m[1][0] = d; to->m[1][1] = e; to->m[1][2] = f;
    to->m[2][0] = g; to->m[2][1] = h; to->m[2][2] = i;
}
static __inline__ void matrix_from_axes(Matrix *to, const Axes *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = 0.0f;
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = 0.0f;
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}
/* a times the transpose of b: what leads from the axes b to the axes a */
static __inline__ Axes turn_between(const Axes *a, const Axes *b) {
    Axes r;
    r.m[0][0] = a->m[0][0] * b->m[0][0] + a->m[0][1] * b->m[0][1] + a->m[0][2] * b->m[0][2];
    r.m[0][1] = a->m[0][0] * b->m[1][0] + a->m[0][1] * b->m[1][1] + a->m[0][2] * b->m[1][2];
    r.m[0][2] = a->m[0][0] * b->m[2][0] + a->m[0][1] * b->m[2][1] + a->m[0][2] * b->m[2][2];
    r.m[1][0] = a->m[1][0] * b->m[0][0] + a->m[1][1] * b->m[0][1] + a->m[1][2] * b->m[0][2];
    r.m[1][1] = a->m[1][0] * b->m[1][0] + a->m[1][1] * b->m[1][1] + a->m[1][2] * b->m[1][2];
    r.m[1][2] = a->m[1][0] * b->m[2][0] + a->m[1][1] * b->m[2][1] + a->m[1][2] * b->m[2][2];
    r.m[2][0] = a->m[2][0] * b->m[0][0] + a->m[2][1] * b->m[0][1] + a->m[2][2] * b->m[0][2];
    r.m[2][1] = a->m[2][0] * b->m[1][0] + a->m[2][1] * b->m[1][1] + a->m[2][2] * b->m[1][2];
    r.m[2][2] = a->m[2][0] * b->m[2][0] + a->m[2][1] * b->m[2][1] + a->m[2][2] * b->m[2][2];
    return r;
}

static __inline__ ps2_u128 normalized(ps2_u128 v) {
    ps2_u128 one, squares;
    PS2_VU0J_ONE(one);
    PS2_VU0J_SQR(squares, v);
    PS2_VU0J_DOT4_TAIL(squares, one);
    PS2_VU0J_MUL_RSQRT(squares, v, squares);
    return squares;
}
static __inline__ void axes_from_matrix(Axes *to, const Matrix *from) {
    f32 a = from->m[0][0], b = from->m[0][1], c = from->m[0][2];
    f32 d = from->m[1][0], e = from->m[1][1], f = from->m[1][2];
    f32 g = from->m[2][0], h = from->m[2][1], i = from->m[2][2];
    to->m[0][0] = a; to->m[0][1] = b; to->m[0][2] = c;
    to->m[1][0] = d; to->m[1][1] = e; to->m[1][2] = f;
    to->m[2][0] = g; to->m[2][1] = h; to->m[2][2] = i;
}
static __inline__ void matrix_from_unit(Matrix *to, ps2_u128 unit) {
    ps2_u128 *row = (ps2_u128 *)(void *)to;
    PS2_VU0J_MICRO_ROWS(row[0], row[1], row[2], row[3], 0x8, unit);
}
/* A unit quaternion as one quadword */
struct Rotation {
    ps2_u128 q;
    Rotation(ps2_u128 from) : q(from) {}
    Rotation(const Rotation &from) : q(from.q) {}
};
/* The axes of a rotation; makes the quaternion a unit one first. */
static __inline__ Axes axes_from(Quaternion *turn) {
    Axes axes;
    Matrix matrix;
    Rotation unit(normalized(PS2_LQ(turn)));
    PS2_SQ(turn, unit.q);
    matrix_from_unit(&matrix, unit.q);
    axes_from_matrix(&axes, &matrix);
    return axes;
}

static __inline__ bool moves_freely(Mover *self) {
    const VEntry *e = &TABLE(self)->is_held;
    return !PS2_CALLFN(s32, (s32), e->fn)(PS2_ADDR(self) + e->offset) && self->rider == 0;
}
static __inline__ s32 turns_with_animation(Mover *self) {
    const VEntry *e = &TABLE(self)->turns_with_animation;
    return PS2_CALLFN(s32, (s32), e->fn)(PS2_ADDR(self) + e->offset);
}
static __inline__ void advance_animation(Mover *self, f32 dt) {
    AnimationMotion *animation = &self->animation;
    const VEntry *e = &((const AnimationTable *)PS2_PTR(self->animation.table))->advance;
    PS2_CALLFN(s32, (s32, f32), e->fn)(PS2_ADDR(animation) + e->offset, dt);
}

static __inline__ f32 between(f32 a, f32 b, f32 t) { return a + (b - a) * t; }
/* The cubic from a to b that starts and ends with the given velocities */
static __inline__ f32 hermite(f32 a, f32 b, f32 va, f32 vb, f32 t) {
    f32 rise = b - a;
    return (((va + vb + rise * -2.0f) * t + (va * -2.0f - vb + rise * 3.0f)) * t + va) * t + a;
}

/* Moves by the animation of the model, and works out velocity and spin from the way it went. */
static __inline__ void move_animated(Mover *self, f32 dt) {
    self->animation.position = self->old_position;
    advance_animation(self, dt);
    self->position = self->animation.position;
    if (turns_with_animation(self)) {
        Quaternion turn;
        copy_quaternion(&turn, &self->animation.turn);
        Axes axes = axes_from(&turn);
        copy_axes(&self->axes, &axes);
        av1_fn_00331bd8(&self->axes, &self->angles);
    }
    self->velocity = way(self->old_position, self->position);
    if (dt != 0.0f) self->velocity = over(self->velocity, number(dt));
    {
        Axes axes = turn_between(&self->axes, &self->old_axes);
        Quaternion turn;
        Matrix matrix;
        f32 length, angle;
        matrix_from_axes(&matrix, &axes);
        av1_fn_00333a40(&matrix, &turn);
        self->spin = PS2_LQ(&turn);
        length = lane_x(vec_length(self->spin));
        if (division_overflows(1.0f, length)) self->spin = vector(0.0f, 1.0f, 0.0f);
        else self->spin = scaled(self->spin, 1.0f / length);
        angle = av1_fn_0037cdc8(length, turn.w) * 2.0f;
        if (division_overflows(angle, dt)) self->spin = zero();
        else self->spin = scaled(self->spin, angle / dt);
    }
}

/* Where the velocity takes it */
static __inline__ Vector ahead_of(const Mover *self, f32 dt) {
    Vector to;
    to.q = plus(self->old_position, scaled(self->velocity, dt));
    return to;
}

/* Moves along the curve on the axes it has, and by the velocity on the others. */
static __inline__ void move_on_curve(Mover *self, f32 dt) {
    f32 t;
    CURVE(self)->time = CURVE(self)->last_time + dt;
    t = clamp(CURVE(self)->time / CURVE(self)->duration, 0.0f, 1.0f);
    if (CURVE(self)->kind == CURVE_LINE) {
        if (CURVE(self)->axes & CURVE_X)
            self->position = with_x(self->position, between(lane_x(CURVE(self)->from), lane_x(CURVE(self)->to), t));
        if (CURVE(self)->axes & CURVE_Y)
            self->position = with_y(self->position, between(lane_y(CURVE(self)->from), lane_y(CURVE(self)->to), t));
        if (CURVE(self)->axes & CURVE_Z)
            self->position = with_z(self->position, between(lane_z(CURVE(self)->from), lane_z(CURVE(self)->to), t));
    } else if (CURVE(self)->kind == CURVE_HERMITE) {
        if (CURVE(self)->axes & CURVE_X) {
            self->position = with_x(self->position, hermite(lane_x(CURVE(self)->from), lane_x(CURVE(self)->to),
                            lane_x(CURVE(self)->from_velocity), lane_x(CURVE(self)->to_velocity), t));
            if (!nearly_zero(dt)) self->velocity = with_x(self->velocity, lane_x(minus_x(self->position, self->old_position)) / dt);
        }
        if (CURVE(self)->axes & CURVE_Y) {
            self->position = with_y(self->position, hermite(lane_y(CURVE(self)->from), lane_y(CURVE(self)->to),
                            lane_y(CURVE(self)->from_velocity), lane_y(CURVE(self)->to_velocity), t));
            if (!nearly_zero(dt)) self->velocity = with_y(self->velocity, lane_y(minus_y(self->position, self->old_position)) / dt);
        }
        if (CURVE(self)->axes & CURVE_Z) {
            self->position = with_z(self->position, hermite(lane_z(CURVE(self)->from), lane_z(CURVE(self)->to),
                            lane_z(CURVE(self)->from_velocity), lane_z(CURVE(self)->to_velocity), t));
            if (!nearly_zero(dt)) self->velocity = with_z(self->velocity, lane_z(minus_z(self->position, self->old_position)) / dt);
        }
    }
    Vector ahead = ahead_of(self, dt);
    if (!(CURVE(self)->axes & CURVE_X)) self->position = with_x_of(self->position, ahead.q);
    if (!(CURVE(self)->axes & CURVE_Y)) self->position = with_y_of(self->position, ahead.q);
    if (!(CURVE(self)->axes & CURVE_Z)) self->position = with_z_of(self->position, ahead.q);
    if (CURVE(self)->time >= CURVE(self)->duration) {
        av1_fn_0030c308(self, 0);
        if (CURVE(self)->axes & CURVE_X) {
            self->velocity = with_x_of(self->velocity, CURVE(self)->to_velocity);
            self->position = with_x_of(self->position, CURVE(self)->to);
        }
        if (CURVE(self)->axes & CURVE_Y) {
            self->velocity = with_y_of(self->velocity, CURVE(self)->to_velocity);
            self->position = with_y_of(self->position, CURVE(self)->to);
        }
        if (CURVE(self)->axes & CURVE_Z) {
            self->velocity = with_z_of(self->velocity, CURVE(self)->to_velocity);
            self->position = with_z_of(self->position, CURVE(self)->to);
        }
    }
}

/* Moves by the velocity, and along with what it stands on. */
static __inline__ void move_freely(Mover *self, f32 dt) {
    self->position = plus(self->old_position, scaled(self->velocity, dt));
    if (self->carrier) {
        s32 below = av1_fn_002eeab8(self);
        if (below == self->carrier) {
            const Mover *carrier = (const Mover *)PS2_PTR(below);
            ps2_u128 now = plus(rotated(self->carried_at, &carrier->axes), carrier->position);
            self->position = plus(self->position, minus(now, self->old_position));
        }
    }
}

/* Moves an object that nobody holds or rides for one frame. */
void func_0030C580(void *mover, f32 dt) {
    Mover *self = (Mover *)mover;
    if (!moves_freely(self)) return;
    if (self->is_animated) move_animated(self, dt);
    else if (self->is_on_curve) move_on_curve(self, dt);
    else move_freely(self, dt);
}
