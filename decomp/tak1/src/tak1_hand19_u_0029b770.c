#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef union {
    ps2_u128 row[4];
    f32 m[4][4];
} Matrix;
typedef struct { f32 sin, cos; } SinCos;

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

enum { MODEL = 1, KIND_MASK = 7, RESTING = 8 };

typedef struct { u8 pad00[0x10]; Matrix transform; } Body;
typedef struct { u8 pad00[0xa4]; s32 body; } Owner;

typedef struct {
    s32 id;
    s32 next;           /* 0x04 */
    s32 owner;          /* 0x08 */
    f32 time;           /* 0x0c: time left, 0 to stay */
    ps2_u128 position;  /* 0x10 */
    ps2_u128 local;     /* 0x20 */
    ps2_u128 angles;    /* 0x30 */
    s32 bone;           /* 0x40: Matrix of the bone it hangs on */
    u16 kind;           /* 0x44: what is attached, and flags */
    s16 pad46;
    s32 instance;       /* 0x48 */
} Attachment;

extern s32 av1_g_00440c8c[];  /* first attachment */
extern f32 av1_g_0043f9bc[];  /* length of this frame */
extern void av1_fn_0029cf48(void *attachment); /* removes an attachment */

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
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
/* Sine and cosine from the VU0 microprogram at 0xd0. */
static __inline__ void sin_cos(f32 angle, f32 *sine, f32 *cosine) {
    SinCos r;
    PS2_VU0J_MICRO2(r.sin, r.cos, 0xd0, angle);
    *sine = r.sin;
    *cosine = r.cos;
}

static __inline__ void matrix_rotate_x(Matrix *to, f32 angle) {
    f32 sine, cosine;
    sin_cos(angle, &sine, &cosine);
    to->m[0][0] = 1.0f;
    to->m[0][1] = 0.0f;
    to->m[0][2] = 0.0f;
    to->m[0][3] = 0.0f;
    to->m[1][0] = 0.0f;
    to->m[1][1] = cosine;
    to->m[1][2] = sine;
    to->m[1][3] = 0.0f;
    to->m[2][0] = 0.0f;
    to->m[2][1] = -sine;
    to->m[2][2] = cosine;
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}

static __inline__ void matrix_rotate_y(Matrix *to, f32 angle) {
    f32 sine, cosine;
    sin_cos(angle, &sine, &cosine);
    to->m[0][0] = cosine;
    to->m[0][1] = 0.0f;
    to->m[0][2] = -sine;
    to->m[0][3] = 0.0f;
    to->m[1][0] = 0.0f;
    to->m[1][1] = 1.0f;
    to->m[1][2] = 0.0f;
    to->m[1][3] = 0.0f;
    to->m[2][0] = sine;
    to->m[2][1] = 0.0f;
    to->m[2][2] = cosine;
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}

static __inline__ void matrix_rotate_z(Matrix *to, f32 angle) {
    f32 sine, cosine;
    sin_cos(angle, &sine, &cosine);
    to->m[0][0] = cosine;
    to->m[0][1] = sine;
    to->m[0][2] = 0.0f;
    to->m[0][3] = 0.0f;
    to->m[1][0] = -sine;
    to->m[1][1] = cosine;
    to->m[1][2] = 0.0f;
    to->m[1][3] = 0.0f;
    to->m[2][0] = 0.0f;
    to->m[2][1] = 0.0f;
    to->m[2][2] = 1.0f;
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}

static __inline__ void matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b) {
    ps2_u128 x = a->row[0], y = a->row[1], z = a->row[2], w = a->row[3];
    ps2_u128 bx = b->row[0], by = b->row[1], bz = b->row[2], bw = b->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(x, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(y, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(z, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(w, bx, by, bz, bw);
    out->row[0] = x;
    out->row[1] = y;
    out->row[2] = z;
    out->row[3] = w;
}

/* Writes a vector as three numbers. */
static __inline__ void write_xyz(ps2_u128 v, f32 *x, f32 *y, f32 *z) {
    f32 second = lane_y(v), third = lane_z(v);
    PS2_MMI_SW_W0(x, v);
    *y = second;
    *z = third;
}
/* A matrix that only moves. */
static __inline__ void set_translation(Matrix *to, ps2_u128 at) {
    to->m[0][0] = 1.0f;
    to->m[0][1] = 0.0f;
    to->m[0][2] = 0.0f;
    to->m[0][3] = 0.0f;
    to->m[1][0] = 0.0f;
    to->m[1][1] = 1.0f;
    to->m[1][2] = 0.0f;
    to->m[1][3] = 0.0f;
    to->m[2][0] = 0.0f;
    to->m[2][1] = 0.0f;
    to->m[2][2] = 1.0f;
    to->m[2][3] = 0.0f;
    write_xyz(at, &to->m[3][0], &to->m[3][1], &to->m[3][2]);
    to->m[3][3] = 1.0f;
}
/* The model to show at a distance. */
static __inline__ s32 model_for(const Node *self, f32 distance) {
    const ModelLevels *levels;
    if (!(self->flags & HAS_LEVELS)) return self->shape;
    levels = (const ModelLevels *)PS2_PTR(self->shape);
    if (distance < levels->u.near_end) return levels->near_model;
    if (distance < levels->middle_end) return levels->middle_model;
    return levels->u.far_model;
}
/* Puts the bounding sphere and box where the node is now. */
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

/* Copies a matrix number by number. */
static __inline__ void matrix_copy(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
}
static __inline__ Matrix matrix_product(const Matrix *a, const Matrix *b) {
    Matrix product;
    matrix_multiply(&product, a, b);
    return product;
}
/* The angles are turns about x, y and z. */
static __inline__ void matrix_rotate(Matrix *to, ps2_u128 angles) {
    Matrix x, y, z, xy;
    matrix_rotate_x(&x, lane_x(angles));
    matrix_rotate_y(&y, lane_y(angles));
    matrix_rotate_z(&z, lane_z(angles));
    matrix_multiply(&xy, &x, &y);
    matrix_multiply(to, &z, &xy);
}
static __inline__ void matrix_translate(Matrix *to, ps2_u128 by) {
    Matrix move;
    set_translation(&move, by);
    matrix_multiply(to, to, &move);
}
static __inline__ ps2_u128 matrix_apply(const Matrix *by, ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, v, by->row[0], by->row[1], by->row[2], by->row[3]);
    return r;
}

/* Puts the model at `turned`, seen from `world`. */
static __inline__ void place_model(Attachment *self, const Matrix *turned, const Matrix *world) {
    Matrix placed = matrix_product(turned, world);
    matrix_copy(&INSTANCE(self)->node.transform, &placed);
}

/* Moves everything that is attached to something, and removes what has run out of time. */
void func_0029B770(void) {
    Attachment *first = (Attachment *)PS2_PTR(av1_g_00440c8c[0]);
    Attachment *next;
    f32 elapsed;

    if (!first) return;
    elapsed = av1_g_0043f9bc[0];
    next = first;
    while (next) {
        Attachment *self = next;
        Matrix world;

        next = (Attachment *)PS2_PTR(self->next);
        if (self->time != 0.0f) {
            self->time -= elapsed;
            if (self->time <= 0.0f) {
                av1_fn_0029cf48(self);
                continue;
            }
        }
        if (self->kind & RESTING) continue;
        matrix_multiply(&world, (const Matrix *)PS2_PTR(self->bone), &((Body *)PS2_PTR(((Owner *)PS2_PTR(self->owner))->body))->transform);
        self->position = matrix_apply(&world, self->local);
        if ((self->kind & KIND_MASK) == MODEL) {
            Matrix turned;

            matrix_rotate(&turned, self->angles);
            matrix_translate(&turned, self->local);
            place_model(self, &turned, &world);
            update_bounds(&INSTANCE(self)->node);
        }
    }
}
