#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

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

/* Stores the centre of a box, which comes back in one 128-bit register. */
static __inline__ void box_center(OpenTakVec3 *out, s32 box) {
    ps2_u128 q = av1_fn_002896f0(box);
    f32 y;
    f32 z;
    PS2_MMI_SW_W0(&out->x, q);
    PS2_MMI_PROT3W_W1_NV(y, q);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, q);
    out->z = z;
}

static __inline__ void vec_set(OpenTakVec3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void vec_sub(OpenTakVec3 *out, const OpenTakVec3 *a, const OpenTakVec3 *b) {
    *out = *a;
    vec_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

static __inline__ f32 vec_length(const OpenTakVec3 *v) {
    OpenTakVec3 squares;
    const f32 *sq = &squares.x;
    f32 length;
    vec_set(&squares, v->x * v->x, v->y * v->y, v->z * v->z);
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
void func_00283CA8(s32 node) {
    if (*(u8 *)PS2_PTR(node + 1) & 0x20) {
        s32 owner = S32_AT(node, 0x78);
        VFN(S32_AT(owner, 0), 0x30)(owner + VDELTA(S32_AT(owner, 0), 0x30), node);
    } else {
        s32 mesh = mesh_at_distance(node, 0.0f);

        if (mesh != 0) {
            Bounds *bounds = (Bounds *)PS2_PTR(node);
            OpenTakVec3 half;

            av1_fn_00289908(mesh + 0x14, node + 0x60, node + 0x10);
            box_center(&bounds->center, node + 0x60);
            vec_sub(&half, &bounds->center, &bounds->min);
            bounds->radius = vec_length(&half);
        }
    }
}
