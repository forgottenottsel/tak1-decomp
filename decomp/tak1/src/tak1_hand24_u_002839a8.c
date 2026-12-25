#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;

typedef struct { s32 methods; Vec3 center; f32 radius; } Model;
/* The bounds of a node in world space. */
typedef struct {
    u8 pad00[0x10];
    Matrix transform;   /* 0x10 */
    Vec3 center;        /* 0x50 */
    f32 radius;         /* 0x5c */
    Vec3 low;           /* 0x60 */
    Vec3 high;          /* 0x6c */
} Node;

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void assign(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
}
/* Moves v by `by` along every axis. */
static __inline__ void vec_set(Vec3 *to, f32 x, f32 y, f32 z) { to->x = x; to->y = y; to->z = z; }
static __inline__ void move_down(Vec3 *to, const Vec3 *from, f32 by) {
    vec_set(to, from->x - by, from->y - by, from->z - by);
}
static __inline__ void move_up(Vec3 *to, const Vec3 *from, f32 by) {
    vec_set(to, from->x + by, from->y + by, from->z + by);
}
static __inline__ void set_box(Node *self) {
    const Vec3 *center = &self->center;
    Vec3 corner = self->center;
    move_down(&corner, center, self->radius);
    self->low = corner;
    move_up(&corner, center, self->radius);
    self->high = corner;
}
static __inline__ ps2_u128 transform(const Matrix *by, const Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0] + by->m[3][0],
                  x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1] + by->m[3][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2] + by->m[3][2]);
}

/* Moves the model's bounding sphere to world space and rebuilds the box around it. */
void func_002839A8(const Model *model, Node *node) {
    assign(&node->center, transform(&node->transform, &model->center));
    set_box(node);
}
