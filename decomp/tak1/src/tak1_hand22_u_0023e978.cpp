#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* The corners of a box, each picking a bound for x, y and z; and its edges, as pairs of corners. */
typedef struct {
    s32 x, y, z;
} CornerBounds;

typedef struct {
    s32 from, to;
} Edge;

extern "C" {
extern u8 av1_g_003e5640[]; /* CornerBounds[8] */
extern u8 av1_g_003e56a0[]; /* Edge[12] */
extern void av1_fn_002855b0(ps2_u128 from, ps2_u128 to, s32 color);
}

typedef struct {
    f32 columns[3][3];
} Rotation;

typedef struct {
    u8 pad_00[4];
    f32 bounds[7];  /* 0x04 */
    s32 rotation;   /* 0x20, Rotation */
    s32 position;   /* 0x24, a point without alignment */
} Box;

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum;
    PS2_VU0J_V3(add, xyzw, sum, a, b);
    return sum;
}

/* Reads three packed floats. */
static __inline__ ps2_u128 load_point(const void *point) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, point);
    return v;
}

static __inline__ ps2_u128 rotate(const Rotation *r, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec_make(x * r->columns[0][0] + y * r->columns[1][0] + z * r->columns[2][0],
                    x * r->columns[0][1] + y * r->columns[1][1] + z * r->columns[2][1],
                    x * r->columns[0][2] + y * r->columns[1][2] + z * r->columns[2][2]);
}

/* A point; it starts without a value. */
struct Point {
    ps2_u128 q;
    Point() {}
};

static __inline__ ps2_u128 box_corner(const f32 *bounds, const CornerBounds *corner) {
    return vec_make(bounds[corner->x], bounds[corner->y], bounds[corner->z]);
}
static __inline__ void draw_edge(const Point *corners, const Edge *edge, s32 color) {
    av1_fn_002855b0(corners[edge->from].q, corners[edge->to].q, color);
}
/* Draws the edges of a rotated box. */
extern "C" void func_0023E978(const Box *box, s32 color) {
    Point corners[8];
    const Rotation *rotation;
    ps2_u128 position;
    u32 i;
    u32 e;

    rotation = (const Rotation *)PS2_PTR(box->rotation);
    position = load_point(PS2_PTR(box->position));
    for (i = 0; i < 8; i++) {
        corners[i].q = vec_add(rotate(rotation, box_corner(box->bounds, (const CornerBounds *)(const void *)av1_g_003e5640 + i)), position);
    }
    for (e = 0; e < 12; e++) draw_edge(corners, (const Edge *)(const void *)av1_g_003e56a0 + e, color);
}
