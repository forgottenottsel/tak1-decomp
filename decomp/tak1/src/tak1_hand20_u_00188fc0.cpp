#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { f32 m[4][4]; } Bone;

/* A piece of armour that can be knocked off. */
typedef struct {
    s32 bone;           /* 0x00, name */
    s32 model;          /* 0x04, name */
    f32 offset[3];      /* 0x08 */
    f32 angles[3];      /* 0x14 */
    f32 size[3];        /* 0x20 */
    f32 spin[3][2];     /* 0x2c, least and most for each axis */
    f32 velocity[3][2]; /* 0x44 */
} Part;

typedef struct {
    u8 pad00[0x0c];
    s32 skeleton; /* 0x0c */
} Model;

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x040 */
    u8 pad050[0x54];
    s32 model;         /* 0x0a4 */
    u8 pad0a8[0x763];
    u8 lost[5];        /* 0x80b, one for each part */
} Gremlin;

typedef struct {
    u8 pad000[0x440];
    ps2_u128 size; /* 0x440 */
} Debris;

extern "C" {
extern s32 av1_g_0042cdf0[2];  /* random generator */
extern u8 av1_g_00433bf0[];  /* one Part for each piece of armour */
extern u8 av1_g_00444350[];  /* loaded models */
extern s32 av1_g_0042ad84;   /* the world */
extern s32 av1_fn_00188f80(s32 self);
extern void av1_fn_00189a38(s32 self);
extern s32 av1_fn_001948e0(s32 self, s32 model, const ps2_u128 *position, const void *turn, const ps2_u128 *spin, const ps2_u128 *velocity, f32 seconds, f32 scale);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_002bfd28(s32 skeleton, s32 index);
extern s32 av1_fn_002c03d0(s32 bone);
extern void av1_fn_002c0e80(s32 bone, ps2_u128 *position);
extern s32 av1_fn_002c4b80(void *models, s32 name, s32 a);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002dcd88(s32 self, s32 name, u8 *index);
extern void av1_fn_002dd0b8(s32 self, s32 index, s32 visible);
extern void av1_fn_002f1990(s32 world, s32 object);
}

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
static __inline__ const Matrix3 *set_rotation_x(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;
    return r;
}
static __inline__ const Matrix3 *set_rotation_z(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f;
    return r;
}
static __inline__ const Matrix3 *set_rotation_y(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;
    return r;
}
/* out = a * b */
static __inline__ void matrix3_multiply(Matrix3 *out, const Matrix3 *a, const Matrix3 *b) {
    out->m[0][0] = a->m[0][0] * b->m[0][0] + a->m[0][1] * b->m[1][0] + a->m[0][2] * b->m[2][0];
    out->m[0][1] = a->m[0][0] * b->m[0][1] + a->m[0][1] * b->m[1][1] + a->m[0][2] * b->m[2][1];
    out->m[0][2] = a->m[0][0] * b->m[0][2] + a->m[0][1] * b->m[1][2] + a->m[0][2] * b->m[2][2];
    out->m[1][0] = a->m[1][0] * b->m[0][0] + a->m[1][1] * b->m[1][0] + a->m[1][2] * b->m[2][0];
    out->m[1][1] = a->m[1][0] * b->m[0][1] + a->m[1][1] * b->m[1][1] + a->m[1][2] * b->m[2][1];
    out->m[1][2] = a->m[1][0] * b->m[0][2] + a->m[1][1] * b->m[1][2] + a->m[1][2] * b->m[2][2];
    out->m[2][0] = a->m[2][0] * b->m[0][0] + a->m[2][1] * b->m[1][0] + a->m[2][2] * b->m[2][0];
    out->m[2][1] = a->m[2][0] * b->m[0][1] + a->m[2][1] * b->m[1][1] + a->m[2][2] * b->m[2][1];
    out->m[2][2] = a->m[2][0] * b->m[0][2] + a->m[2][1] * b->m[1][2] + a->m[2][2] * b->m[2][2];
}
static __inline__ void matrix3_copy(Matrix3 *to, const Matrix3 *from) {
    to->m[0][0] = from->m[0][0]; to->m[0][1] = from->m[0][1]; to->m[0][2] = from->m[0][2];
    to->m[1][0] = from->m[1][0]; to->m[1][1] = from->m[1][1]; to->m[1][2] = from->m[1][2];
    to->m[2][0] = from->m[2][0]; to->m[2][1] = from->m[2][1]; to->m[2][2] = from->m[2][2];
}
/* m = m * by */
static __inline__ void matrix3_turn(Matrix3 *m, const Matrix3 *by) {
    Matrix3 product;
    matrix3_multiply(&product, m, by);
    matrix3_copy(m, &product);
}
static __inline__ void set_identity(Matrix3 *m) {
    m->m[0][0] = 1.0f; m->m[0][1] = 0.0f; m->m[0][2] = 0.0f;
    m->m[1][0] = 0.0f; m->m[1][1] = 1.0f; m->m[1][2] = 0.0f;
    m->m[2][0] = 0.0f; m->m[2][1] = 0.0f; m->m[2][2] = 1.0f;
}
/* The turn of a bone, without its place. */
static __inline__ void set_turn(Matrix3 *m, const Bone *bone) {
    m->m[0][0] = bone->m[0][0]; m->m[0][1] = bone->m[0][1]; m->m[0][2] = bone->m[0][2];
    m->m[1][0] = bone->m[1][0]; m->m[1][1] = bone->m[1][1]; m->m[1][2] = bone->m[1][2];
    m->m[2][0] = bone->m[2][0]; m->m[2][1] = bone->m[2][1]; m->m[2][2] = bone->m[2][2];
}
static __inline__ Matrix3 product_of(const Matrix3 *a, const Matrix3 *b) {
    Matrix3 r;
    matrix3_multiply(&r, a, b);
    return r;
}
static __inline__ void assign(Matrix3 *to, Matrix3 from) { matrix3_copy(to, &from); }
static __inline__ void rotate_x(Matrix3 *m, f32 angle) {
    Matrix3 turn;
    matrix3_turn(m, set_rotation_x(&turn, angle));
}
static __inline__ void rotate_y(Matrix3 *m, f32 angle) {
    Matrix3 turn;
    matrix3_turn(m, set_rotation_y(&turn, angle));
}
static __inline__ void rotate_z(Matrix3 *m, f32 angle) {
    Matrix3 turn;
    matrix3_turn(m, set_rotation_z(&turn, angle));
}
static __inline__ ps2_u128 rotate(ps2_u128 v, const Matrix3 *by) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0],
                    x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1],
                    x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2]);
}

static __inline__ void vec_set(ps2_u128 *v, f32 x, f32 y, f32 z) { *v = vec_make(x, y, z); }

static __inline__ const Part *part_at(s32 index) { return (const Part *)(const void *)av1_g_00433bf0 + index; }
static __inline__ u8 *flag_at(u8 *flags, s32 index) { return flags + index; }
static __inline__ f32 random_in(const f32 *range) { return av1_fn_002c5f90(av1_g_0042cdf0, range[0], range[1]); }

/* Knocks a piece of armour off a gremlin: hides it and throws a loose copy of it into the world. */
extern "C" void func_00188FC0(s32 object, s32 index) {
    Gremlin *self = (Gremlin *)PS2_PTR(object);
    u8 *lost = flag_at(self->lost, index);
    if (!*lost) {
        const Part *part = part_at(index);
        Matrix3 turn;
        Matrix3 boneTurn;
        u8 boneIndex;
        ps2_u128 position;
        ps2_u128 spin;
        ps2_u128 velocity;
        s32 bone;
        s32 debris;

        av1_fn_002dcd88(object, part->bone, &boneIndex);
        bone = av1_fn_002bfd28(((const Model *)PS2_PTR(self->model))->skeleton, boneIndex);
        set_turn(&boneTurn, (const Bone *)PS2_PTR(av1_fn_002c03d0(bone)));
        set_identity(&turn);
        rotate_x(&turn, part->angles[0]);
        rotate_y(&turn, part->angles[1]);
        rotate_z(&turn, part->angles[2]);
        assign(&turn, product_of(&turn, &boneTurn));
        av1_fn_002c0e80(bone, &position);
        position = vec_add(position, self->position);
        vec_set(&spin, part->offset[0], part->offset[1], part->offset[2]);
        spin = rotate(spin, &turn);
        position = vec_add(position, spin);
        {
            f32 x = random_in(part->velocity[0]);
            f32 y = random_in(part->velocity[1]);
            vec_set(&velocity, x, y, random_in(part->velocity[2]));
        }
        {
            f32 x = random_in(part->spin[0]);
            f32 y = random_in(part->spin[1]);
            vec_set(&spin, x, y, random_in(part->spin[2]));
        }
        debris = av1_fn_001948e0(av1_fn_0021d158(sizeof(Debris)), av1_fn_002c4b80(av1_g_00444350, part->model, 0), &position, &turn, &spin, &velocity, 3.0f, 1.0f);
        ((Debris *)PS2_PTR(debris))->size = vec_make(part->size[0], part->size[1], part->size[2]);
        av1_fn_002f1990(av1_g_0042ad84, debris);
        av1_fn_002dd0b8(object, boneIndex, 0);
        *lost = 1;
        if (av1_fn_00188f80(object)) av1_fn_00189a38(object);
    }
}
