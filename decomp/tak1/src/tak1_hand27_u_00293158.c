#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;

/* A C++ pointer to a member function, and an entry of a class's method table. */
typedef struct { s16 adjust; s16 index; union { s32 call; s16 table; } u; } Member;
typedef struct { s16 adjust; s16 index; s32 call; } __attribute__((aligned(8))) Method;

/* The neighbours of a vertex: a run in the mesh's list that ends here and starts where the previous vertex's ends. */
typedef struct { u8 pad00[0x10]; u16 end; u8 pad12[0xa]; } Links;

typedef struct {
    u8 pad00[4];
    s32 links;       /* 0x04: one per vertex */
    u8 pad08[0x14];
    s32 neighbours;  /* 0x1c: vertex numbers; the top bit starts a new strip */
} Mesh;

typedef struct { s32 pad00; s32 mesh; } Shape;

#define NEW_STRIP 0x8000
#define MESH(shape) ((const Mesh *)PS2_PTR((shape)->mesh))
#define LINKS(shape) ((const Links *)PS2_PTR(MESH(shape)->links))
#define NEIGHBOURS(shape) ((const u16 *)PS2_PTR(MESH(shape)->neighbours))

/* Asks a shape where a vertex is, through the member function that `place` points to. */
#define CALL_PLACE(shape, place, vertex) __extension__ ({ \
        Method method; \
        s32 index = (place).index; \
        s32 call, adjust, self; \
        if (index >= 0) { \
            method = ((const Method *)PS2_PTR(*(const s32 *)PS2_PTR(PS2_ADDR(shape) + (place).u.table)))[index - 1]; \
            call = method.call; \
        } else { \
            call = (place).u.call; \
        } \
        adjust = (place).adjust; \
        self = index >= 0 ? method.adjust + adjust : adjust; \
    (const Vec3 *)PS2_PTR(PS2_CALLFN(s32, (s32, s32), call)(PS2_ADDR(shape) + self, vertex)); })

static __inline__ void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }
/* The way from one point to another. */
static __inline__ ps2_u128 between(const Vec3 *to, const Vec3 *from) {
    Vec3 way;
    ps2_u128 v;

    vec3_set(&way, to->x - from->x, to->y - from->y, to->z - from->z);
    PS2_MMI_LOAD_UNALIGNED_SEP(v, &way);
    return v;
}
static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_ACC(acc);
    ps2_u128 v;
    PS2_VU0J_OPMULA_T(acc, a, b);
    PS2_VU0J_OPMSUB_T(v, b, a, acc);
    return v;
}
static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_VU0J_VF0_VF0(sub, xyzw, v); return v; }
static __inline__ f32 length(ps2_u128 v) {
    ps2_u128 one, d, sum;
    PS2_VU0J_ACC(acc);
    f32 square;

    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, d, v, v);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(sum, one, acc, d);
    PS2_VU0J_QMFC2(square, sum);
    PS2_FPU_SQRT_S(square, square);
    return square;
}
static __inline__ ps2_u128 scale(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}
static __inline__ ps2_u128 normalise(ps2_u128 v) {
    s32 bits;
    f32 size;
    PS2_FPU_MFC1(bits, length(v));
    PS2_FPU_MTC1(size, bits);
    return scale(v, 1.0f / size);
}

/* The normal of a vertex: the sum of the normals of the triangles that its neighbours form around it. */
s32 func_00293158(const Shape *shape, s32 vertex, ps2_u128 *normal, Member place) {
    const Vec3 *ring[3]; /* the last three neighbours */
    const Vec3 *centre = CALL_PLACE(shape, place, vertex);
    ps2_u128 sum = zero();
    s32 found = 0;
    u32 first = vertex != 0 ? LINKS(shape)[vertex - 1].end : 0;
    u32 i;
    s32 run = 0; /* neighbours seen since the strip started */

    for (i = first; i < LINKS(shape)[vertex].end; i++) {
        const Vec3 *point = CALL_PLACE(shape, place, NEIGHBOURS(shape)[i] & 0x7fff);

        ring[i % 3] = point;
        if (run == 2) {
            ps2_u128 a = between(ring[(i - 2) % 3], point);
            ps2_u128 b = between(ring[(i - 1) % 3], centre);
            found = 1;
            sum = add(sum, cross(a, b));
            run = !(NEIGHBOURS(shape)[i] & NEW_STRIP);
        } else if (NEIGHBOURS(shape)[i] & NEW_STRIP) {
            if (i != first) {
                ps2_u128 a = between(ring[(i - 1) % 3], centre);
                ps2_u128 b = between(ring[i % 3], centre);
                found = 1;
                sum = add(sum, cross(a, b));
            }
            run = 0;
        } else {
            run++;
        }
    }
    switch (run) {
    case 1: {
        ps2_u128 last = between(ring[(i - 1) % 3], centre);
        ps2_u128 next = between(CALL_PLACE(shape, place, NEIGHBOURS(shape)[first] & 0x7fff), centre);
        found = 1;
        sum = add(sum, cross(last, next));
        break;
    }
    case 2: {
        const Vec3 *before = ring[(i - 2) % 3];
        const Vec3 *point = CALL_PLACE(shape, place, NEIGHBOURS(shape)[first] & 0x7fff);
        ps2_u128 a = between(before, point);
        ps2_u128 b = between(ring[(i - 1) % 3], centre);
        found = 1;
        sum = add(sum, cross(a, b));
        break;
    }
    }
    if (found) {
        *normal = normalise(sum);
        return 1;
    }
    return 0;
}
