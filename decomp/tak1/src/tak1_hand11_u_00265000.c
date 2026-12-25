#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 heap);
extern void av1_fn_00285460(s32 self, s32 node, s32 matrices, s32 count);
extern s32 av1_fn_00289908(s32 box, s32 matrix_box, s32 matrix);
extern ps2_u128 av1_fn_002896f0(s32 box);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VFN(vt, o) PS2_CALLFN(void, (s32, s32), S32_AT(vt, (o) + 4))
#define VDELTA(vt, o) (*(s16 *)PS2_PTR((vt) + (o)))

typedef struct {
    u8 pad0[0x50];
    OpenTakVec3 center; /* 0x50 */
    f32 radius;         /* 0x5c */
    OpenTakVec3 min;    /* 0x60 */
} Bounds;

/* A flat grid of cells that is drawn as one render node. */
typedef struct {
    s32 pad00;
    OpenTakVec3 center;  /* 0x04 */
    f32 radius;          /* 0x10 */
    OpenTakVec3 min;     /* 0x14 */
    OpenTakVec3 max;     /* 0x20 */
    u8 pad2c[0x64];
    s32 node;            /* 0x90 */
    s32 pad94;
    s32 width, height;   /* 0x98: in cells */
    f32 cell_width;      /* 0xa0 */
    f32 cell_height;     /* 0xa4 */
    u8 pada8[0x28];
    s32 matrices;        /* 0xd0 */
    u8 lit;              /* 0xd4 */
} Grid;

/* Stores the centre of a box, which comes back in one 128-bit register. */
static __inline__ OpenTakVec3 vec_assign(OpenTakVec3 *out, ps2_u128 q) {
    f32 y;
    f32 z;
    PS2_MMI_SW_W0(&out->x, q);
    PS2_MMI_PROT3W_W1_NV(y, q);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    out->z = z;
    return *out;
}
static __inline__ void box_center(OpenTakVec3 *out, s32 box) { vec_assign(out, av1_fn_002896f0(box)); }

/* Stores the first three lanes. */
static __inline__ void vec_store(OpenTakVec3 *out, ps2_u128 q) {
    f32 y;
    f32 z;
    PS2_MMI_SW_W0(&out->x, q);
    PS2_MMI_PROT3W_W1_NV(y, q);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    out->z = z;
}

static __inline__ void box_center_store(OpenTakVec3 *out, s32 box) { vec_store(out, av1_fn_002896f0(box)); }


static __inline__ void vec_set(OpenTakVec3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void vec_sub(OpenTakVec3 *out, const OpenTakVec3 *a, const OpenTakVec3 *b) {
    *out = *a;
    vec_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Distance between two points. */
static __inline__ f32 vec_distance(const OpenTakVec3 *a, const OpenTakVec3 *b) {
    OpenTakVec3 difference, squares;
    const f32 *d = &difference.x;
    const f32 *sq = &squares.x;
    f32 length;
    vec_sub(&difference, a, b);
    vec_set(&squares, d[0] * d[0], d[1] * d[1], d[2] * d[2]);
    PS2_FPU_SQRT_S(length, sq[0] + sq[1] + sq[2]);
    return length;
}

/* Mesh of a node at the given view distance: nodes with flag 4 hold a level-of-detail set with two ranges. */
static __inline__ s32 mesh_at_distance(s32 node, f32 distance) {
    s32 mesh = S32_AT(node, 0x78);
    if (*(u16 *)PS2_PTR(node + 2) & 4) {
        if (distance < F32_AT(mesh, 8)) {
            mesh = S32_AT(mesh, 0);
        } else if (distance < F32_AT(mesh, 12)) {
            mesh = S32_AT(mesh, 4);
        } else {
            mesh = S32_AT(mesh, 8);
        }
    }
    return mesh;
}

/* Updates a render node's bounds: world box from its mesh, then the sphere around that box. Special nodes do it themselves. */
static __inline__ void node_update_bounds(s32 node) {
    if (*(u8 *)PS2_PTR(node + 1) & 0x20) {
        s32 owner = S32_AT(node, 0x78);
        VFN(S32_AT(owner, 0), 0x30)(owner + VDELTA(S32_AT(owner, 0), 0x30), node);
    } else {
        s32 mesh = mesh_at_distance(node, 0.0f);

        if (mesh != 0) {
            Bounds *bounds = (Bounds *)PS2_PTR(node);

            av1_fn_00289908(mesh + 0x14, node + 0x60, node + 0x10);
            box_center_store(&bounds->center, node + 0x60);
            bounds->radius = vec_distance(&bounds->center, &bounds->min);
        }
    }
}

#define FLAGS1(node) (*(u8 *)PS2_PTR((node) + 1))
#define FLAGS2(node) (*(u16 *)PS2_PTR((node) + 2))

static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }

/* Sets a 4x4 matrix to the identity. */
static __inline__ void matrix_identity(ps2_u128 *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    m[0] = x;
}

/* Creates the grid's render node, sets its flags and works out its bounds. Returns 1. */
s32 func_00265000(Grid *self, s32 transparent) {
    self->node = av1_fn_0021ca78(0xb0, 0x10, 0);
    self->matrices = av1_fn_0021ca78(0x40, 0x10, 0);
    vec_set(&self->min, 0.0f, 0.0f, -1.0f);
    vec_set(&self->max, (f32)self->width * self->cell_width, (f32)self->height * self->cell_height, 1.0f);
    box_center(&self->center, PS2_ADDR(&self->min));
    self->radius = larger((f32)self->width * self->cell_width, (f32)self->height * self->cell_height);
    av1_fn_00285460(PS2_ADDR(self), self->node, self->matrices, 1);
    FLAGS1(self->node) |= 1;
    FLAGS2(self->node) |= 0x2000;
    if (transparent) {
        FLAGS2(self->node) |= 8;
        FLAGS1(self->node) |= 0x82;
        FLAGS2(self->node) |= 0x400;
    }
    if (!self->lit) FLAGS2(self->node) |= 0x80;
    matrix_identity((ps2_u128 *)PS2_PTR(self->node + 0x10));
    node_update_bounds(self->node);
    return 1;
}
