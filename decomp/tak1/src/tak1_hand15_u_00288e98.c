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

typedef struct { f32 sine, cosine; } SineCosine;

#define S32_AT(address) (*(s32 *)PS2_PTR(address))

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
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
static __inline__ void move_down(Vec3 *to, const Vec3 *from, f32 by) {
    f32 y = from->y - by, z = from->z - by, x = from->x - by;
    to->x = x;
    to->y = y;
    to->z = z;
}
static __inline__ void move_up(Vec3 *to, const Vec3 *from, f32 by) {
    f32 y = from->y + by, z = from->z + by, x = from->x + by;
    to->x = x;
    to->y = y;
    to->z = z;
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
static __inline__ void set_translation(Matrix *r, ps2_u128 by, f32 y, f32 z) {
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    PS2_MMI_SW_W0(&r->m[3][0], by);
    r->m[3][1] = y;
    r->m[3][2] = z;
    r->m[3][3] = 1.0f;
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
static __inline__ ps2_u128 position_of(const Matrix *m) { return vector(m->m[3][0], m->m[3][1], m->m[3][2]); }

static __inline__ void set_rotation(Matrix *to, ps2_u128 angles) {
    Matrix x, y, z, turn;
    set_rotation_x(&x, lane_x(angles));
    set_rotation_y(&y, lane_y(angles));
    set_rotation_z(&z, lane_z(angles));
    multiply(&turn, &x, &y);
    multiply(to, &z, &turn);
}
static __inline__ void translate(Matrix *m, ps2_u128 by) {
    Matrix step;
    set_translation(&step, by, lane_y(by), lane_z(by));
    multiply(m, m, &step);
}
static __inline__ void update_bounds(Node *self) {
    if (self->kind & HAS_METHODS) {
        s32 methods = S32_AT(self->shape);
        PS2_CALLFN(void, (s32, void *), S32_AT(methods + 0x24))(self->shape + *(s16 *)PS2_PTR(methods + 0x20), self);
    } else {
        const Model *model = (const Model *)PS2_PTR(model_for(self, 0.0f));
        if (model) {
            assign(&self->center, transform(&self->transform, &model->center));
            set_box(self);
        }
    }
}

/* Turns a node to the given angles without moving it, and updates its bounds. */
void func_00288E98(s32 address, const ps2_u128 *angles) {
    Node *self = (Node *)PS2_PTR(address);
    ps2_u128 position = position_of(&self->transform);
    set_rotation(&self->transform, *angles);
    translate(&self->transform, position);
    update_bounds(self);
}
