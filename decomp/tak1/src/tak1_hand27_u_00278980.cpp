#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 columns[4];
} Matrix;

typedef struct {
    u8 pad00[0x50];
    ps2_u128 position;     /* 0x50 */
    ps2_u128 local_offset; /* 0x60 */
    u8 pad70[0x10];
} Vertex;

typedef struct {
    u8 pad00[0x40];
    s32 owner;          /* 0x40 */
    u8 pad44[0x4c];
    Matrix transform;   /* 0x90 */
    u8 padd0[0x40];
    ps2_u128 origin;    /* 0x110 */
    f32 level;          /* 0x120 */
    s32 first_value;    /* 0x124 */
    s32 second_value;   /* 0x128 */
    f32 width;          /* 0x12c */
    f32 inv_width;      /* 0x130 */
    f32 depth;          /* 0x134 */
    f32 inv_depth;      /* 0x138 */
    u8 kind;            /* 0x13c */
    u8 mode;            /* 0x13d */
    u8 pad13e[0x16];
    s32 vertices;       /* 0x154 */
    s32 vertex_count;   /* 0x158 */
    u8 pad15c[0x14];
    s32 texture;        /* 0x170 */
    u8 pad174[0x30];
    u8 marks[0x38];     /* 0x1a4 */
    u16 frame;          /* 0x1dc */
    u8 pad1de[2];
    u8 cells[0x20];     /* 0x1e0 */
} Surface;

extern "C" {
extern s32 av1_fn_00277cb8(void *self, u8 style);
extern void av1_fn_002829c8(void *grid, s32 shift, s32 elem_size, s32 fill, s32 value);
extern void av1_fn_00278ea0(void *self);
extern void av1_fn_00282a90(void *grid, s32 shift, s32 elem_size, s32 fill, s32 value);
extern void av1_fn_00278c68(void *self, f32 low, f32 high);
extern void av1_fn_00278de8(void *self, u32 flags);
extern s32 av1_fn_0028c110(void *name, s32 a1, s32 a2);
extern s32 av1_fn_0028d5c0(s32 a0, const char *name, s32 value, s32 a3);
extern u8 av1_g_00428fe8[];
extern s32 av1_fn_0027b5c0(void *self, s32 count, f32 speed, f32 damping);
extern void av1_fn_0027b5a0(void *self, s32 value);
extern void av1_fn_00278c60(void *self);
}

#define VERTEX(self, i) (((Vertex *)PS2_PTR((self)->vertices))[i])

/* One over a number. */
static __inline__ f32 inverse(f32 v) { return 1.0f / v; }

static __inline__ f32 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

static __inline__ ps2_u128 transform_point(const Matrix *m, const ps2_u128 *p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, *p, m->columns[0], m->columns[1], m->columns[2], m->columns[3]);
    return r;
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}

/* The length's bits, in a general register as retail's helper returns them. */
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, vec_dot(v, v));
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }

static __inline__ void vec_normalize(ps2_u128 *v) { *v = vec_scale(*v, inverse(as_float(vec_length(*v)))); }

static __inline__ f32 length_squared(const ps2_u128 *vector) { return vec_dot(*vector, *vector); }

/* Sets up a surface of waves: its size, texture and simulation, and the place of every vertex. Returns 0 if it fails. */
extern "C" s32 func_00278980(Surface *self, void *name, s32 owner, u32 flags, const ps2_u128 *origin, s32 vertex_count, s32 vertices, u8 mode,
                             f32 width, f32 depth, f32 level, f32 speed, f32 damping, u8 kind, s32, s32, s32 keep_frame, s32 count,
                             u8 style) {
    s32 image;
    s32 i;
    self->level = level;
    self->origin = *origin;
    self->first_value = 0;
    self->second_value = 0;
    self->owner = owner;
    self->width = width;
    self->inv_width = inverse(width);
    self->depth = depth;
    self->inv_depth = inverse(depth);
    if (!av1_fn_00277cb8(self, style)) return 0;
    if (count > 0) count = 4;
    self->vertices = vertices;
    self->vertex_count = vertex_count;
    self->mode = mode;
    self->kind = kind;
    av1_fn_002829c8(self->cells, 4, 4, 0, 0);
    av1_fn_00278ea0(self);
    av1_fn_00282a90(self->marks, 4, 1, 1, -1);
    if (flags & 0x10) av1_fn_00278c68(self, 0.0f, 0.5f);
    if (flags & 0xf) av1_fn_00278de8(self, flags);
    image = av1_fn_0028c110(name, 0, 0);
    if (!image) return 0;
    self->texture = av1_fn_0028d5c0(0x82, (const char *)av1_g_00428fe8, image, 0);
    if (!self->texture) return 0;
    if (!keep_frame) self->frame = 0;
    if (av1_fn_0027b5c0(self, count, speed, damping)) {
        av1_fn_0027b5a0(self, 1);
        if (flags & 0x20) av1_fn_00278c60(self);
    }
    for (i = 0; i < self->vertex_count; i++) {
        if (length_squared(&VERTEX(self, i).local_offset) > 0.0f) {
            VERTEX(self, i).position = transform_point(&self->transform, &VERTEX(self, i).local_offset);
            vec_normalize(&VERTEX(self, i).position);
        }
    }
    return 1;
}
