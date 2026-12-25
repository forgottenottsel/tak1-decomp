#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0043f9a0[]; /* the game clock */
extern s32 av1_g_0042ac64;  /* point flags: held in place */
extern s32 av1_g_0042ac68;  /* point flags: moves */
extern void av1_fn_0029d8e0(const void *at, void *flow, s32 size);
extern s32 av1_fn_002bfd28(s32 model, s32 part);
extern s32 av1_fn_002c09a8(s32 model, void *part, const void *name);
extern void av1_fn_002e85d0(s32 body);

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;
typedef struct { ps2_u128 q; } Vector; /* the game's vector class: sums and averages are kept in memory */
typedef struct { f32 sine, cosine; } SineCosine;
typedef struct { u8 pad00[0x1c]; f32 step; } Clock;

typedef struct { u8 pad00[0xd0]; s32 model; } ModelOwner;

/* What a point follows */
typedef struct {
    s32 owner;               /* 0x00: ModelOwner */
    u8 pad04[0x2c];
    ps2_u128 position;       /* 0x30 */
} Joint;

typedef struct {
    s32 unk00;
    s32 flags;               /* 0x04 */
    u8 pad08[0x18];
    ps2_u128 position;       /* 0x20 */
    ps2_u128 velocity;       /* 0x30 */
    ps2_u128 force;          /* 0x40 */
    ps2_u128 old_force;      /* 0x50 */
    u8 pad60[0x30];
} Point;

typedef struct {
    u8 pad00[8];
    s32 count;               /* 0x008 */
    s32 joints;              /* 0x00c: Joint[count] */
    u8 pad10[0x40];
    s32 next;                /* 0x050 */
    s32 points;              /* 0x054: Point[count] */
    u8 pad58[4];
    f32 rate;                /* 0x05c */
    u8 pad60[0x20];
    ps2_u128 flow;           /* 0x080 */
    f32 speed;               /* 0x090: of the body against the flow */
    s32 last;                /* 0x094: last point that moves */
    f32 interval;            /* 0x098 */
    u8 pad9c[2];
    u8 has_part;             /* 0x09e */
    char part_name[0x11];    /* 0x09f */
    ps2_u128 offset;         /* 0x0b0 */
    ps2_u128 angles;         /* 0x0c0 */
    s32 part;                /* 0x0d0 */
    u8 padd4[0xc];
    Matrix part_place;       /* 0x0e0 */
    u8 padd120[0x10];
    u8 touched;              /* 0x130 */
    u8 pad131[0xf];
    Matrix place;            /* 0x140 */
} Body;

enum { POINT_FIXED = 1, POINT_CAN_FIX = 2, POINT_ACTIVE = 8, POINT_TOUCHED_SHIFT = 4 };

#define POINTS(body) ((Point *)PS2_PTR((body)->points))
#define JOINTS(body) ((Joint *)PS2_PTR((body)->joints))
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}
static __inline__ void set_rotation_x(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;    r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_y(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;   r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}
/* Turns around x, then y, then z. */
static __inline__ void set_rotation(Matrix *to, ps2_u128 angles) {
    Matrix x, y, z, turn;
    set_rotation_x(&x, lane_x(angles));
    set_rotation_y(&y, lane_y(angles));
    set_rotation_z(&z, lane_z(angles));
    multiply(&turn, &x, &y);
    multiply(to, &z, &turn);
}

static __inline__ void set_position(Matrix *to, ps2_u128 position) {
    PS2_MMI_SW_W0(&to->m[3][0], position);
    to->m[3][1] = lane_y(position);
    to->m[3][2] = lane_z(position);
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
/* The way from one position to another */
static __inline__ ps2_u128 vec_between(ps2_u128 from, ps2_u128 to) { return vec_sub(to, from); }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

static __inline__ void vec_add_to(Vector *to, ps2_u128 v) { to->q = vec_add(to->q, v); }
static __inline__ void vec_scale_by(ps2_u128 *v, f32 by) { *v = vec_scale(*v, by); }
static __inline__ void vec_clear(ps2_u128 *v) { *v = vec_zero(); }

/* |v|, as the bits of a float */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_SQR(squares, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } bits;
    bits.f = x;
    return (bits.u >> 23) & 0xff;
}

/* True when a / b could overflow, or b is zero or denormal. */
static __inline__ ps2_bool8 division_overflows(f32 a, f32 b) {
    u32 e = exponent(b);
    if (e != 0) return !(exponent(a) < e + 0x7f);
    return 1;
}

static __inline__ ps2_bool8 point_moves(const Point *point) {
    return (point->flags & av1_g_0042ac68) && !(point->flags & av1_g_0042ac64);
}

/* Lets the points of a soft body follow the joints of its model, measures how fast the body moves against the flow around
 * it, and places the part it hangs from. Goes on with the next body of the chain. */
void func_002E85D0(Body *self) {
    Vector position;
    Vector velocity;
    s32 active, i;
    if (!division_overflows(self->rate, self->interval)) {
        f32 by = self->rate / self->interval;
        for (i = 0; i < self->count; i++) {
            POINTS(self)[i].velocity = vec_scale(vec_between(POINTS(self)[i].position, JOINTS(self)[i].position), by);
            POINTS(self)[i].position = JOINTS(self)[i].position;
            POINTS(self)[i].old_force = POINTS(self)[i].force;
        }
    }
    position.q = vec_make(0.0f, 0.0f, 0.0f);
    velocity.q = vec_make(0.0f, 0.0f, 0.0f);
    active = 0;
    self->touched = 0;
    for (i = 0; i < self->count; i++) {
        if (POINTS(self)[i].flags & POINT_ACTIVE) {
            active++;
            vec_add_to(&position, POINTS(self)[i].position);
            vec_add_to(&velocity, POINTS(self)[i].velocity);
        }
        self->touched = (((POINTS(self)[i].flags >> POINT_TOUCHED_SHIFT) & 1) | self->touched) != 0;
    }
    vec_clear(&self->flow);
    self->speed = 0.0f;
    if (active > 0) {
        f32 share = 1.0f / (f32)active;
        velocity.q = vec_scale(velocity.q, share);
        position.q = vec_scale(position.q, share);
        av1_fn_0029d8e0(&position, &self->flow, sizeof(position));
        if (!division_overflows(1.0f, CLOCK->step)) vec_scale_by(&self->flow, 1.0f / CLOCK->step);
        else vec_clear(&self->flow);
        PS2_BITS_F32(self->speed, vec_length(vec_sub(self->flow, velocity.q)));
    }
    if (self->touched && self->has_part) {
        u8 part;
        if (av1_fn_002c09a8(((const ModelOwner *)PS2_PTR(JOINTS(self)->owner))->model, &part, self->part_name)) {
            self->part = av1_fn_002bfd28(((const ModelOwner *)PS2_PTR(JOINTS(self)->owner))->model, part);
            set_rotation(&self->part_place, self->angles);
            set_position(&self->part_place, self->offset);
        } else {
            self->part = 0;
            set_rotation(&self->place, self->angles);
            set_position(&self->place, self->offset);
        }
    }
    if (POINTS(self)->flags & POINT_CAN_FIX) POINTS(self)->flags |= POINT_FIXED;
    for (self->last = self->count - 1; self->last > 0; self->last--) {
        if (point_moves(&POINTS(self)[self->last])) break;
    }
    if (self->next) av1_fn_002e85d0(self->next);
}
