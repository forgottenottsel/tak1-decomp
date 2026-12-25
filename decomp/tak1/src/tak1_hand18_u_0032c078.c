#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;

typedef struct { s32 methods; Vec3 center; f32 radius; } Model;
/* Three models and the distances where they change. The game reads the third word both as a distance and as the far model. */
typedef struct { s32 near_model; s32 middle_model; union { s32 far_model; f32 near_end; } u; f32 middle_end; } ModelLevels;

enum { HAS_LEVELS = 0x04, HAS_METHODS = 0x20 };

typedef struct {
    u8 pad00;
    u8 kind;
    u16 flags;
    u8 pad04[0xc];
    Matrix transform;   /* 0x10 */
    Vec3 center;        /* 0x50 */
    f32 radius;         /* 0x5c */
    Vec3 low;           /* 0x60 */
    Vec3 high;          /* 0x6c */
    s32 shape;          /* 0x78 */
} Node;

#define S32_AT(address) (*(const s32 *)PS2_PTR(address))

typedef struct {
    u8 pad_000[0xa4];
    s32 node;               /* 0x0a4 */
    u8 pad_0a8[0xf8];
    Vec3 half_size;         /* 0x1a0 */
    u8 pad_1ac[0x144];
    ps2_u128 scale;         /* 0x2f0 */
    u8 pad_300[0x120];
    f32 radius;             /* 0x420 */
} Actor;

/* The part of a class's method table with the call that updates the sphere and box. */
typedef struct {
    u8 pad00[0x20];
    s16 offset;             /* 0x20 */
    u8 pad22[2];
    s32 update_bounds;      /* 0x24 */
} Methods;

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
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
static __inline__ s32 model_for(const Node *self, f32 distance) {
    const ModelLevels *levels;
    if (!(self->flags & HAS_LEVELS)) return self->shape;
    levels = (const ModelLevels *)PS2_PTR(self->shape);
    if (distance < levels->u.near_end) return levels->near_model;
    if (distance < levels->middle_end) return levels->middle_model;
    return levels->u.far_model;
}
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 square_root(f32 a) { f32 r; PS2_FPU_SQRT_S(r, a); return r; }
static __inline__ f32 length_squared(const Vec3 *v) {
    Vec3 squares;
    vec_set(&squares, v->x * v->x, v->y * v->y, v->z * v->z);
    return squares.x + squares.y + squares.z;
}
static __inline__ void update_bounds(Node *node) {
    if (node->kind & HAS_METHODS) {
        s32 shape = node->shape;
        const Methods *methods = (const Methods *)PS2_PTR(S32_AT(shape));
        PS2_CALLFN(void, (s32, Node *), methods->update_bounds)(shape + methods->offset, node);
    } else {
        s32 model = model_for(node, 0.0f);
        if (model) {
            assign(&node->center, transform(&node->transform, &((const Model *)PS2_PTR(model))->center));
            set_box(node);
        }
    }
}

/* Fits the model's sphere round the actor at its present scale, then updates the sphere's centre and box. */
void func_0032C078(Actor *self) {
    f32 squared = length_squared(&self->half_size);
    f32 radius = self->radius * larger(lane_x(self->scale), larger(lane_y(self->scale), lane_z(self->scale)));

    ((Node *)PS2_PTR(self->node))->radius = square_root(larger(squared, radius * radius));
    update_bounds((Node *)PS2_PTR(self->node));
}
