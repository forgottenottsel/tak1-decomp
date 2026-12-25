#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[4][4]; } Matrix;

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

typedef struct { u8 pad00[0x10]; Node node; } Instance;

enum { MODEL = 1 };

typedef struct {
    s32 id;
    s32 pad04;
    s32 owner;          /* 0x08 */
    f32 amount;         /* 0x0c */
    ps2_u128 position;  /* 0x10 */
    ps2_u128 local;     /* 0x20 */
    ps2_u128 colour;    /* 0x30 */
    s32 pad40;
    s16 kind;           /* 0x44 */
    s16 pad46;
    s32 instance;       /* 0x48 */
} Attachment;

extern void *av1_fn_0029b5c0(void);
extern s32 av1_fn_0029c9d0(void *owner, ps2_u128 from, ps2_u128 to, void *attachment);
extern void av1_fn_0029cf48(void *attachment);
extern s32 av1_fn_002a13b8(void *attachment);
extern s32 av1_fn_002ae3e8(void *node, s32, s32);

#define S32_AT(address) (*(s32 *)PS2_PTR(address))
#define INSTANCE(attachment) ((Instance *)PS2_PTR((attachment)->instance))

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void set_yz(Vec3 *to, f32 y, f32 z) {
    to->y = y;
    to->z = z;
}
static __inline__ Vec3 store(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    set_yz(to, lane_y(v), lane_z(v));
    return *to;
}
static __inline__ void assign(Vec3 *to, ps2_u128 v) { store(to, v); }
static __inline__ void set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}
static __inline__ void move_down(Vec3 *to, const Vec3 *from, f32 by) {
    Vec3 v;
    set(&v, from->x - by, from->y - by, from->z - by);
    *to = v;
}
static __inline__ void move_up(Vec3 *to, const Vec3 *from, f32 by) {
    Vec3 v;
    set(&v, from->x + by, from->y + by, from->z + by);
    *to = v;
}
static __inline__ void set_box(Node *self) {
    move_down(&self->low, &self->center, self->radius);
    move_up(&self->high, &self->center, self->radius);
}
static __inline__ ps2_u128 transform(const Matrix *by, const Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0] + by->m[3][0],
                  x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1] + by->m[3][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2] + by->m[3][2]);
}
/* A matrix that only moves. */
static __inline__ void set_translation(Matrix *to, ps2_u128 at) {
    f32 *m = &to->m[0][0];
    f32 y, z;
    m[0] = 1.0f;
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
    PS2_MMI_SW_W0(&m[12], at);
    z = lane_z(at);
    y = lane_y(at);
    m[13] = y;
    m[14] = z;
    m[15] = 1.0f;
}
static __inline__ s32 model_for(const Node *self, const Matrix *at) {
    const ModelLevels *levels;
    f32 distance = at->m[0][1];
    if (!(self->flags & HAS_LEVELS)) return self->shape;
    levels = (const ModelLevels *)PS2_PTR(self->shape);
    if (distance < levels->u.near_end) return levels->near_model;
    if (distance < levels->middle_end) return levels->middle_model;
    return levels->u.far_model;
}
/* Puts the bounding sphere and box where the node is now. */
static __inline__ void update_bounds(Node *self, const Matrix *at) {
    if (self->kind & HAS_METHODS) {
        s32 methods = S32_AT(self->shape);
        PS2_CALLFN(void, (s32, void *), S32_AT(methods + 0x24))(self->shape + *(s16 *)PS2_PTR(methods + 0x20), self);
    } else {
        const Model *model = (const Model *)PS2_PTR(model_for(self, at));
        if (model) {
            assign(&self->center, transform(&self->transform, &model->center));
            set_box(self);
        }
    }
}

/* Each row of the identity is the one below it rotated by a lane, from vf0 = (0, 0, 0, 1). */
static __inline__ void set_identity(Matrix *to) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(y, 0x10, to);
    PS2_VU0J_SQC2(z, 0x20, to);
    PS2_VU0J_SQC2_VF0(0x30, to);
    *(ps2_u128 *)(void *)to = x;
}

/* Attaches a model to `owner` between two points. Returns the attachment's id, or 0. */
s32 func_0029BE90(Model *model, void *owner, ps2_u128 from, ps2_u128 to, f32 amount) {
    Attachment *self = (Attachment *)av1_fn_0029b5c0();
    Matrix *at;

    if (!self) return 0;
    if (!av1_fn_0029c9d0(owner, from, to, self) || !(self->instance = av1_fn_002a13b8(self))) {
        av1_fn_0029cf48(self);
        return 0;
    }
    INSTANCE(self)->node.shape = PS2_ADDR(model);
    INSTANCE(self)->node.radius = model->radius;
    set_identity(&INSTANCE(self)->node.transform);
    at = &INSTANCE(self)->node.transform;
    set_translation(at, self->position);
    update_bounds(&INSTANCE(self)->node, at);
    av1_fn_002ae3e8(&INSTANCE(self)->node, 0, 0);
    self->owner = PS2_ADDR(owner);
    self->kind = MODEL;
    self->amount = amount;
    return self->id;
}
