#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A cloth: `width` x `height` vertices of `stride` bytes each, stored row by row. */
typedef struct {
    u8 pad00[0x28];
    s32 vertices;        /* 0x28 */
    s32 stride;          /* 0x2c */
} Mesh;
typedef struct {
    u8 pad00[0x98];
    s32 width, height;   /* 0x98 */
    u8 pada0[0x10];
    s32 mesh;            /* 0xb0 */
} Cloth;

static __inline__ ps2_u128 vec_zero(void) { ps2_u128 r; PS2_VU0J_VF0_VF0(sub, xyzw, r); return r; }
/* A vector; it starts without a value. */
struct Vector {
    ps2_u128 v;
    Vector() {
#if !defined(__mips__)
        v = PS2_U128_ZERO;
#endif
    }
    explicit Vector(ps2_u128 v_) : v(v_) {}
};

extern "C" ps2_u128 func_00265898(const Cloth *self, s32 column, s32 row);

static __inline__ const OpenTakVec3 *vertex_at(const Cloth *cloth, s32 column, s32 row) {
    const Mesh *mesh = (const Mesh *)PS2_PTR(cloth->mesh);
    return (const OpenTakVec3 *)PS2_PTR(mesh->vertices + mesh->stride * (column + row * cloth->width));
}
/* Vertex at a grid position, or null outside the cloth. */
static __inline__ const OpenTakVec3 *find_vertex(const Cloth *cloth, s32 column, s32 row) {
    if (column < 0 || column >= cloth->width || row < 0 || row >= cloth->height) return 0;
    return vertex_at(cloth, column, row);
}

static __inline__ ps2_u128 load_unaligned(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}
/* to - from */
static __inline__ ps2_u128 edge(const OpenTakVec3 *to, const OpenTakVec3 *from) {
    OpenTakVec3 d;
    f32 x = to->x - from->x, y = to->y - from->y, z = to->z - from->z;
    d.x = x;
    d.y = y;
    d.z = z;
    return load_unaligned((const ps2_u128 *)(const void *)&d);
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 r, k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_CROSS(r, a, b);
    return r;
}
/* Length as raw bits. */
static __inline__ s32 vec_length_bits(ps2_u128 v) {
    ps2_u128 one;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_ADDAY_T(acc, v);
    PS2_VU0J_MADDZK_T(v, one, acc, v);
    PS2_VU0J_QMFC2(length, v);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 vec_length(ps2_u128 v) {
    f32 length;
    PS2_FPU_MTC1(length, vec_length_bits(v));
    return length;
}
static __inline__ ps2_u128 vec_normalize(ps2_u128 v) { return vec_scale(v, 1.0f / vec_length(v)); }

/* Normal of the cloth at a vertex: the cross products of its edges to the eight neighbours, added up. */
ps2_u128 func_00265898(const Cloth *self, s32 column, s32 row) {
    const OpenTakVec3 *around[8];
    Vector normal(vec_zero());
    const OpenTakVec3 *center = vertex_at(self, column, row);

    around[0] = find_vertex(self, column + 1, row);
    around[1] = find_vertex(self, column + 1, row + 1);
    around[2] = find_vertex(self, column, row + 1);
    around[3] = find_vertex(self, column - 1, row + 1);
    around[4] = find_vertex(self, column - 1, row);
    around[5] = find_vertex(self, column - 1, row - 1);
    around[6] = find_vertex(self, column, row - 1);
    around[7] = find_vertex(self, column + 1, row - 1);
    Vector edges[8];
    if (around[0]) edges[0].v = edge(around[0], center);
    if (around[1]) edges[1].v = edge(around[1], center);
    if (around[2]) edges[2].v = edge(around[2], center);
    if (around[3]) edges[3].v = edge(around[3], center);
    if (around[4]) edges[4].v = edge(around[4], center);
    if (around[5]) edges[5].v = edge(around[5], center);
    if (around[6]) edges[6].v = edge(around[6], center);
    if (around[7]) edges[7].v = edge(around[7], center);
    if (around[0] && around[1]) normal.v = vec_add(normal.v, vec_cross(edges[0].v, edges[1].v));
    if (around[1] && around[2]) normal.v = vec_add(normal.v, vec_cross(edges[1].v, edges[2].v));
    if (around[2] && around[3]) normal.v = vec_add(normal.v, vec_cross(edges[2].v, edges[3].v));
    if (around[3] && around[4]) normal.v = vec_add(normal.v, vec_cross(edges[3].v, edges[4].v));
    if (around[4] && around[5]) normal.v = vec_add(normal.v, vec_cross(edges[4].v, edges[5].v));
    if (around[5] && around[6]) normal.v = vec_add(normal.v, vec_cross(edges[5].v, edges[6].v));
    if (around[6] && around[7]) normal.v = vec_add(normal.v, vec_cross(edges[6].v, edges[7].v));
    if (around[7] && around[0]) normal.v = vec_add(normal.v, vec_cross(edges[7].v, edges[0].v));
    return vec_normalize(normal.v);
}
