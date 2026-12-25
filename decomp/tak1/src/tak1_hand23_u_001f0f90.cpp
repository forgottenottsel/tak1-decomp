#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* draws a line */
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 color);
/* the corner numbers of the 12 edges of a box */
extern s32 av1_g_003e56a0[][2];
}

/* The constructor does nothing; the loops over arrays stay in the program. */
struct Vector {
    ps2_u128 v;
    Vector() {}
};

typedef struct { f32 z, x; } CirclePoint;

/* A number that is handed to the vector unit as its bits. */
typedef union { f32 value; s32 bits; } Scalar;

typedef struct {
    u8 pad_00[8];
    f32 half_width;
    f32 back, front;
    f32 bottom, top;
} Bounds;

typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;
    f32 matrix[9];
    u8 pad_074[0x234];
    Bounds bounds;
} Actor;

typedef struct {
    u8 pad_00[0x3c];
    f32 radius;
} Tuning;

typedef struct {
    s32 tuning;
    u8 pad_004[0x1f8];
    u32 point_count;
} Ground;

typedef struct {
    s32 actor;
    u8 pad_0004[0xe4];
    Ground ground;
    u8 pad_02e8[0xcd8];
    s32 points;
    u8 pad_0fc4[0x4c];
    Scalar height;
    u8 pad_1014[12];
    ps2_u128 foot;
    u8 pad_1030[0x98];
    Scalar step;
} Controller;

static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static inline ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
static inline ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
/* Vector times a 3x3 matrix. */
static inline ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

/* Scalars that stay in lane x of a vector register. */
static inline ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
static inline ps2_u128 y_minus(ps2_u128 v, const Scalar *by) {
    ps2_u128 d;
    PS2_VU0J_QMTC2(d, by->bits);
    PS2_VU0J_VBC(sub, x, y, d, v, d);
    PS2_VU0J_VBC_VF0(add, y, x, d, d);
    return d;
}
static inline ps2_u128 x_plus(ps2_u128 v, f32 by) {
    ps2_u128 d = from_f32(by);
    PS2_VU0J_VBC(add, x, x, v, v, d);
    return v;
}
static inline ps2_u128 x_plus_at(ps2_u128 v, const Scalar *by) {
    ps2_u128 d;
    PS2_VU0J_QMTC2(d, by->bits);
    PS2_VU0J_VBC(add, x, x, v, v, d);
    return v;
}
static inline ps2_u128 plus_z(f32 by, ps2_u128 v) {
    ps2_u128 d = from_f32(by);
    PS2_VU0J_VBC(add, z, x, d, d, v);
    return d;
}
static inline void set_x(ps2_u128 *v, ps2_u128 x) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, x, r, x); *v = r; }
static inline void set_y(ps2_u128 *v, ps2_u128 y) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, y, r, y); *v = r; }
static inline void set_z(ps2_u128 *v, ps2_u128 z) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, z, r, z); *v = r; }
static inline void copy_x(ps2_u128 *v, ps2_u128 from) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, x, x, r, from); *v = r; }
static inline void copy_y(ps2_u128 *v, ps2_u128 from) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, y, y, r, from); *v = r; }
static inline void copy_z(ps2_u128 *v, ps2_u128 from) { ps2_u128 r = *v; PS2_VU0J_VBCK_VF0(add, z, z, r, from); *v = r; }

static inline const Actor *actor_of(const Controller *self) { return (const Actor *)PS2_PTR(self->actor); }

/* Lists the corners of an actor's bounding box, in the actor's own space. */
static inline void list_corners(Vector *corners, const Bounds *b) {
    corners[0].v = vec_make(-b->half_width, b->top, b->front);
    corners[1].v = vec_make(b->half_width, b->top, b->front);
    corners[2].v = vec_make(-b->half_width, b->top, b->back);
    corners[3].v = vec_make(b->half_width, b->top, b->back);
    corners[4].v = vec_make(-b->half_width, b->bottom, b->front);
    corners[5].v = vec_make(b->half_width, b->bottom, b->front);
    corners[6].v = vec_make(-b->half_width, b->bottom, b->back);
    corners[7].v = vec_make(b->half_width, b->bottom, b->back);
}

/* A point of the circle, counted from 1. */
static inline const CirclePoint *circle_point(const Controller *self, u32 number) {
    const CirclePoint *points = (const CirclePoint *)PS2_PTR(self->points) - 1;
    return points + number;
}

/* Moves the end of a wall segment to a point on the circle around the actor. */
static inline void place_on_circle(Controller *self, ps2_u128 *low, ps2_u128 *high, const CirclePoint *point) {
    set_x(low, x_plus(((Actor *)PS2_PTR(self->actor))->position, ((Tuning *)PS2_PTR(self->ground.tuning))->radius * point->x));
    copy_x(high, *low);
    set_z(low, plus_z(((Tuning *)PS2_PTR(self->ground.tuning))->radius * point->z, ((Actor *)PS2_PTR(self->actor))->position));
    copy_z(high, *low);
}

static inline void draw_edge(const Vector *corners, s32 from, s32 to) { av1_fn_002855b0(corners[from].v, corners[to].v, 5); }

/* Draws the actor's bounding box and the cylinder it uses to stand on the ground. */
extern "C" void func_001F0F90(Controller *self) {
    Vector corners[8];
    Ground *ground;
    u32 i;
    list_corners(corners, &actor_of(self)->bounds);
    for (i = 0; i < 8; i++) corners[i].v = vec_add(rotate(actor_of(self)->matrix, corners[i].v), actor_of(self)->position);
    for (i = 0; i < 12; i++) {
        draw_edge(corners, av1_g_003e56a0[i][0], av1_g_003e56a0[i][1]);
    }
    ground = &self->ground;
    Vector low[2];
    Vector high[2];
#if !defined(__mips__)
    /* The game never sets the w lanes; the PC compiler wants a value. */
    low[0].v = low[1].v = high[0].v = high[1].v = vec_make(0.0f, 0.0f, 0.0f);
#endif
    copy_y(&low[0].v, self->foot);
    set_y(&high[0].v, x_plus_at(y_minus(low[0].v, &self->step), &self->height));
    copy_y(&low[1].v, low[0].v);
    copy_y(&high[1].v, high[0].v);
    place_on_circle(self, &low[0].v, &high[0].v, circle_point(self, ground->point_count));
    for (i = 0; i < ground->point_count; i++) {
        place_on_circle(self, &low[1].v, &high[1].v, (const CirclePoint *)PS2_PTR(self->points) + i);
        av1_fn_002855b0(low[0].v, low[1].v, 2);
        av1_fn_002855b0(high[0].v, high[1].v, 2);
        av1_fn_002855b0(low[1].v, high[1].v, 2);
        low[0].v = low[1].v;
        high[0].v = high[1].v;
    }
}
