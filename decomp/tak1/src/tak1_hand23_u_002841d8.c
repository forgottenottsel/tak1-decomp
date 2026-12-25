#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[8];
    s32 view;        /* 0x08: direction from the eye, not aligned */
    u8 pad_0c[0xc4];
    ps2_u128 normal; /* 0xd0 */
    u8 pad_e0[0x10];
} Vertex;

typedef struct {
    u8 pad_00[0x94];
    s32 vertices;    /* 0x94: Vertex, one row per strip */
    s32 row_length;  /* 0x98 */
} Mesh;

typedef struct {
    u8 pad_00[0x50];
    ps2_u128 direction; /* 0x50 */
} Light;

typedef struct { f32 u, v; } TexCoord;

static __inline__ ps2_u128 load_unaligned(const void *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED_SEP(v, at);
    return v;
}
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 v; PS2_VU0J_V3(sub, xyzw, v, a, b); return v; }
static __inline__ ps2_u128 vec_dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, v, dot;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, v, a, b);
    PS2_VU0J_ADDAY_H(acc, v);
    PS2_VU0J_MADDZ_H(dot, one, acc, v);
    return dot;
}
static __inline__ f32 vec_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 f32_max(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }
static __inline__ f32 f32_min(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 clamp(f32 x, f32 low, f32 high) { return f32_min(f32_max(x, low), high); }
/* `v` mirrored about the axis `n`. */
static __inline__ ps2_u128 reflect(ps2_u128 n, ps2_u128 v) {
    ps2_u128 dot = vec_dot(n, v);
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, 2.0f);
    PS2_VU0J_VBCK(mul, x, x, k, k, dot);
    PS2_VU0J_VBC(mul, x, xyzw, n, n, k);
    return vec_sub(n, v);
}

#define VERTICES(mesh) ((const Vertex *)PS2_PTR((mesh)->vertices))

/* Texture coordinate of the highlight of a light on one vertex. */
void func_002841D8(const Mesh *mesh, s32 column, s32 row, s32 unused, const Light *light, TexCoord *out) {
    const Vertex *vertex = &VERTICES(mesh)[row * mesh->row_length + column];
    f32 shine = vec_x(vec_dot(reflect(load_unaligned(PS2_PTR(vertex->view)), light->direction), vertex->normal));
    (void)unused;
    shine = clamp(2.0f * (shine * shine - 0.75f), 0.0f, 1.0f);
    out->u = shine;
    out->v = shine;
}
