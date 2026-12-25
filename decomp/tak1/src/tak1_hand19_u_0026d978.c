#include "ps2_types.h"
#include "ps2_vu0_mmi.h"


extern u8 av1_g_700023d0[];
/* A random number from 0 to 1, and one from -1 to 1. */
extern f32 av1_fn_00331598(void);
extern f32 av1_fn_003315d0(void);
extern f32 av1_fn_0026f1c8(void *normal, void *kind, f32 x, f32 z, f32 top, f32 radius);
extern void av1_fn_0026d2b8(s32 self, s32 part, s32 kind);
extern void av1_fn_0026f0f0(ps2_u128 axis, ps2_u128 up, void *matrix);
extern void av1_fn_00271b60(s32 body, s32 frozen);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VFN(vt, o) PS2_CALLFN(void, (s32, s32), S32_AT(vt, (o) + 4))
#define VDELTA(vt, o) (*(s16 *)PS2_PTR((vt) + (o)))

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 right; f32 w0; Vec3 up; f32 w1; Vec3 forward; f32 w2; Vec3 position; f32 w3; } Mat4;

/* The moving body of a part. */
typedef struct {
    u8 pad000[0x100];
    s32 shape;         /* 0x100: its radius is at 8 */
    f32 progress;      /* 0x104: place along the path */
} Body;

/* One part of a group: a render node with its bounds. */
typedef struct {
    u8 kind;
    u8 flags1;
    u16 flags2;
    u8 pad04[0x0c];
    Mat4 matrix;       /* 0x10 */
    Vec3 centre;       /* 0x50 */
    f32 radius;        /* 0x5c */
    Vec3 min;          /* 0x60 */
    Vec3 max;          /* 0x6c */
    s32 mesh;          /* 0x78 */
    u8 pad7c[0x10];
    s32 state;         /* 0x8c */
    u8 pad90[0x70];
    Body body;         /* 0x100 */
} Part;

/* Where parts are placed: along a path, or in a box in front of an object. */
typedef struct {
    s32 object;        /* 0x00: its position is at 0x40 */
    u8 pad04[0x1c];
    ps2_u128 forward;  /* 0x20 */
    ps2_u128 side;     /* 0x30 */
    f32 bias;          /* 0x40 */
    u8 pad44[4];
    f32 start;         /* 0x48 */
    u8 pad4c[4];
    f32 width;         /* 0x50 */
    f32 length;        /* 0x54 */
    u8 pad58[8];
    s32 path;          /* 0x60 */
} Emitter;

static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Stores the first three lanes and returns the stored vector. */
static __inline__ Vec3 vec3_assign(Vec3 *out, ps2_u128 v) {
    PS2_MMI_SW_W0(&out->x, v);
    out->y = vec_y(v);
    out->z = vec_z(v);
    return *out;
}

/* A point moved by a matrix. */
static __inline__ ps2_u128 transform_point(const Mat4 *m, const Vec3 *v) {
    return vec3(v->x * m->right.x + v->y * m->up.x + v->z * m->forward.x + m->position.x,
                v->x * m->right.y + v->y * m->up.y + v->z * m->forward.y + m->position.y,
                v->x * m->right.z + v->y * m->up.z + v->z * m->forward.z + m->position.z);
}

static __inline__ void vec3_set(Vec3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}

/* Adds the same amount to, or takes it from, every component. */
static __inline__ void vec3_add_all(Vec3 *out, const Vec3 *v, f32 amount) {
    Vec3 sum;
    vec3_set(&sum, v->x + amount, v->y + amount, v->z + amount);
    *out = sum;
}
static __inline__ void vec3_sub_all(Vec3 *out, const Vec3 *v, f32 amount) {
    Vec3 difference;
    vec3_set(&difference, v->x - amount, v->y - amount, v->z - amount);
    *out = difference;
}

/* Mesh of a node at the given view distance: nodes with flag 4 hold a level-of-detail set with two ranges. */
static __inline__ s32 mesh_at_distance(const Part *part, f32 distance) {
    s32 set;
    if (!(part->flags2 & 4)) return part->mesh;
    set = part->mesh;
    if (distance < F32_AT(set, 8)) return S32_AT(set, 0);
    if (distance < F32_AT(set, 12)) return S32_AT(set, 4);
    return S32_AT(set, 8);
}

/* Moves the centre of the mesh's sphere to its place in the world. */
static __inline__ void part_place_centre(Part *part, const Vec3 *centre) {
    vec3_assign(&part->centre, transform_point(&part->matrix, centre));
}

/* Moves a node's sphere to its mesh's place in the world and sets the box around it. */
static __inline__ void part_update_bounds(Part *part) {
    if (part->flags1 & 0x20) {
        s32 owner = part->mesh;
        VFN(S32_AT(owner, 0), 0x20)(owner + VDELTA(S32_AT(owner, 0), 0x20), PS2_ADDR(part));
    } else {
        s32 mesh = mesh_at_distance(part, 0.0f);
        if (mesh != 0) {
            part_place_centre(part, (const Vec3 *)PS2_PTR(mesh + 4));
            vec3_sub_all(&part->min, &part->centre, part->radius);
            vec3_add_all(&part->max, &part->centre, part->radius);
        }
    }
}

static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, s);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }

/* Length of a vector, returned as float bits. */
static __inline__ s32 vec_len(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 d;
    PS2_VU0J_ACC(acc);
    f32 sq;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(one, one, acc, d);
    PS2_VU0J_QMFC2(sq, one);
    PS2_FPU_SQRT_S(sq, sq);
    PS2_FPU_MFC1(bits, sq);
    return bits;
}
static __inline__ ps2_u128 vec_normal(ps2_u128 v) {
    f32 len;
    PS2_FPU_MTC1(len, vec_len(v));
    return vec_scale(v, 1.0f / len);
}
static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }

static __inline__ void body_set_progress(Body *body, f32 progress) { body->progress = progress; }
static __inline__ f32 body_radius(const Body *body) { return F32_AT(body->shape, 8); }
static __inline__ void matrix_set_position(Mat4 *m, ps2_u128 v) {
    PS2_MMI_SW_W0(&m->position.x, v);
    m->position.y = vec_y(v);
    m->position.z = vec_z(v);
}
/* Stands a matrix on the ground: its up axis is the normal, its heading is random. */
static __inline__ void matrix_stand(Mat4 *m, ps2_u128 normal) {
    f32 x = av1_fn_003315d0();
    f32 z = av1_fn_003315d0();
    av1_fn_0026f0f0(normal, vec_normal(vec3(x, 0.0f, z)), m);
}

/* A random place from 0 to 1 along the emitter, pushed on by its bias. */
static __inline__ f32 random_place(const Emitter *emitter) { return (av1_fn_00331598() + emitter->bias) * 0.5f + 0.5f; }

/* Position and direction of the emitter's path at a place along it. */
static __inline__ ps2_u128 path_position(s32 path, f32 place) {
    s32 vtable = S32_AT(path, 0x14);
    return PS2_CALLFN(ps2_u128, (s32, f32), S32_AT(vtable, 0x14))(path + VDELTA(vtable, 0x10), place);
}
static __inline__ ps2_u128 path_direction(s32 path, f32 place) {
    s32 vtable = S32_AT(path, 0x14);
    return PS2_CALLFN(ps2_u128, (s32, f32), S32_AT(vtable, 0x1c))(path + VDELTA(vtable, 0x18), place);
}

/* Places a part at a random spot of its emitter: on the ground, turned at random and at rest. */
void func_0026D978(s32 self, Emitter *emitter, Part *part) {
    ps2_u128 position;
    ps2_u128 normal;
    u16 kind[8];
    f32 ground;
    part->flags2 &= ~1;
    if (emitter->path != 0) {
        f32 place = random_place(emitter) * emitter->length + emitter->start;
        ps2_u128 side;
        f32 offset;
        body_set_progress(&part->body, place);
        position = path_position(emitter->path, place);
        offset = emitter->width * av1_fn_003315d0();
        side = vec_cross(path_direction(emitter->path, place), *(const ps2_u128 *)(const void *)av1_g_700023d0);
        part->state = 0;
        position = vec_add(position, vec_scale(side, offset));
    } else {
        f32 place;
        f32 width;
        f32 offset;
        position = *(const ps2_u128 *)PS2_PTR(emitter->object + 0x40);
        place = random_place(emitter);
        position = vec_add(position, vec_scale(emitter->forward, emitter->length * place));
        width = emitter->width + place * emitter->width * 4.0f;
        offset = av1_fn_003315d0() * width;
        position = vec_add(position, vec_scale(emitter->side, offset));
    }
    ground = av1_fn_0026f1c8(&normal, kind, vec_x(position), vec_z(position), 100000.0f, 0.5f);
    set_y(&position, ground + body_radius(&part->body));
    av1_fn_0026d2b8(self, PS2_ADDR(part), kind[0]);
    matrix_stand(&part->matrix, normal);
    matrix_set_position(&part->matrix, position);
    av1_fn_00271b60(PS2_ADDR(&part->body), 1);
    part_update_bounds(part);
}
