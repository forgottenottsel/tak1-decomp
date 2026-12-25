#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3_288c40;

typedef struct {
    u8 kind;       /* 0x00 */
    u8 flags;      /* 0x01 */
    u16 flags2;    /* 0x02 */
    u8 pad04[0xc];
    f32 m[4][4];   /* 0x10 */
    Vec3_288c40 center; /* 0x50 */
    f32 radius;    /* 0x5c */
    Vec3_288c40 min;    /* 0x60 */
    Vec3_288c40 max;    /* 0x6c */
    s32 mesh;      /* 0x78 */
} Node_288c40;

typedef struct {
    u8 pad00[4];
    Vec3_288c40 center; /* 0x04 */
} Mesh_288c40;

typedef struct {
    s32 near, middle, far; /* 0x00 */
} MeshSet_288c40;

#define S32_AT_288c40(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT_288c40(p, o) (*(f32 *)PS2_PTR((p) + (o)))

static __inline__ ps2_u128 vec_288c40(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void vec_store_288c40(Vec3_288c40 *out, ps2_u128 v) {
    f32 y, z;
    PS2_MMI_SW_W0(&out->x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    out->z = z;
}

/* Makes the row-major 4x4 matrix m a translation by `to`. */
static __inline__ void set_translation_288c40(f32 *m, ps2_u128 to) {
    f32 y, z;
    PS2_MMI_PROT3W_W1_NV(y, to);
    PS2_MMI_PEXTUW_Z_W2_NV(z, to);
    m[0] = 1.0f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = 1.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f;
    m[11] = 0.0f;
    PS2_MMI_SW_W0(&m[12], to);
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}

/* Mesh of a node at the given view distance: nodes with flag 4 hold a set with two ranges. */
static __inline__ s32 mesh_at_distance_288c40(const Node_288c40 *node, f32 distance) {
    if (!(node->flags2 & 4)) return node->mesh;
    {
        s32 set = node->mesh;
        if (distance < F32_AT_288c40(set, 8)) return S32_AT_288c40(set, 0);
        if (distance < F32_AT_288c40(set, 12)) return S32_AT_288c40(set, 4);
        return S32_AT_288c40(set, 8);
    }
}

static __inline__ ps2_u128 transform_288c40(const Vec3_288c40 *p, f32 (*m)[4]) {
    return vec_288c40(p->x * m[0][0] + p->y * m[1][0] + p->z * m[2][0] + m[3][0],
                  p->x * m[0][1] + p->y * m[1][1] + p->z * m[2][1] + m[3][1],
                  p->x * m[0][2] + p->y * m[1][2] + p->z * m[2][2] + m[3][2]);
}

/* a moved by -r along every axis. */
static __inline__ void vec_sub_288c40(Vec3_288c40 *out, const Vec3_288c40 *a, f32 r) {
    f32 x, y, z;
    y = a->y - r;
    z = a->z - r;
    x = a->x - r;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* a moved by +r along every axis. */
static __inline__ void vec_add_288c40(Vec3_288c40 *out, const Vec3_288c40 *a, f32 r) {
    f32 x, y, z;
    y = a->y + r;
    z = a->z + r;
    x = a->x + r;
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Makes the box of a node enclose its bounding sphere. */
static __inline__ void box_from_sphere_288c40(Node_288c40 *node) {
    const Vec3_288c40 *center = &node->center;
    Vec3_288c40 corner = node->center;
    vec_sub_288c40(&corner, center, node->radius);
    node->min = corner;
    vec_add_288c40(&corner, center, node->radius);
    node->max = corner;
}

/* Moves a node to a point without rotation and updates its bounds. Special nodes update theirs themselves. */
void func_00288C40(s32 handle, const ps2_u128 *to) {
    Node_288c40 *node = (Node_288c40 *)PS2_PTR(handle);
    set_translation_288c40(node->m[0], *to);
    if (node->flags & 0x20) {
        s32 owner = node->mesh;
        s32 table = S32_AT_288c40(owner, 0);
        PS2_CALLFN(void, (s32, s32), S32_AT_288c40(table, 0x24))(owner + *(s16 *)PS2_PTR(table + 0x20), PS2_ADDR(node));
    } else {
        s32 mesh = mesh_at_distance_288c40(node, 0.0f);
        if (mesh != 0) {
            vec_store_288c40(&node->center, transform_288c40(&((Mesh_288c40 *)PS2_PTR(mesh))->center, node->m));
            box_from_sphere_288c40(node);
        }
    }
}
