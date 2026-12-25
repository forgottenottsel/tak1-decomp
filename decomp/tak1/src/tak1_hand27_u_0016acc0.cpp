#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* the next argument, a float */
extern f32 av1_fn_002be0f8(s32 script, s32 args);
extern void av1_fn_00322968(void *mover, void *points, s32 count, s32 mode);
}

class Vector {
public:
    ps2_u128 v;

    Vector() {}
};
static __inline__ ps2_u128 lane_x(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(x, v, to); return v; }
static __inline__ Vector with_x(Vector v, f32 to) { Vector r; r.v = lane_x(v.v, to); return r; }
static __inline__ ps2_u128 lane_y(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(y, v, to); return v; }
static __inline__ Vector with_y(Vector v, f32 to) { Vector r; r.v = lane_y(v.v, to); return r; }
static __inline__ ps2_u128 lane_z(ps2_u128 v, f32 to) { PS2_VU0J_SETI_K(z, v, to); return v; }
static __inline__ Vector with_z(Vector v, f32 to) { Vector r; r.v = lane_z(v.v, to); return r; }


typedef struct {
    s16 adjust;         /* 0x00 */
    s16 index;          /* 0x02 */
    s32 call;           /* 0x04 */
} Virtual;

typedef struct {
    u8 pad_00[0x18];
    Virtual direction;  /* 0x18 */
} PathTable;

typedef struct {
    u8 pad_00[0x14];
    s32 table;          /* 0x14: PathTable */
} Path;

/* Moves an object along a curve. */
typedef struct {
    s32 unk_00;
    s32 path;           /* 0x04: Path */
    u8 pad_08[8];
    f32 at;             /* 0x10: how far along the path it is */
} Mover;

typedef struct {
    u8 pad_000[0x40];
    Vector position;    /* 0x040 */
    u8 pad_050[0x450];
    Mover mover;        /* 0x4a0 */
} Object;

typedef struct {
    u8 pad_00[0xc8];
    s32 object;         /* 0xc8: the Object it runs for */
} Script;

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 times(ps2_u128 v, f32 k) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, q);
    return v;
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* Whether n / d could overflow, or d is zero or denormal. */
static __inline__ bool division_overflows(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return true;
}

/* A float from its bits, left where they are (for a look at the exponent). */
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
/* The same, moved to a float register. */
static __inline__ f32 to_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 root;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(root, sum);
    PS2_FPU_SQRT_S(root, root);
    PS2_FPU_MFC1(bits, root);
    return bits;
}

/* Makes a vector one long; returns false when it is too short for that. */
static __inline__ bool normalize(Vector *v) {
    s32 size = length(v->v);
    if (division_overflows(1.0f, as_float(size))) return false;
    v->v = times(v->v, 1.0f / to_float(size));
    return true;
}

/* Which way the mover is going. */
static __inline__ ps2_u128 mover_direction(const Mover *mover) {
    const Virtual *direction = &((const PathTable *)PS2_PTR(((const Path *)PS2_PTR(mover->path))->table))->direction;
    return PS2_CALLFN(ps2_u128, (s32, f32), direction->call)(mover->path + direction->adjust, mover->at);
}

/* Script call: moves its object along a curve to a point. */
extern "C" void func_0016ACC0(s32 script, s32 args) {
    Vector unset;
#if !defined(__mips__)
    unset.v = PS2_U128_ZERO; /* the game leaves the fourth lane unset */
#endif
    Vector high = with_z(unset, av1_fn_002be0f8(script, args));
    Vector level = with_y(high, av1_fn_002be0f8(script, args));
    Vector goal = with_x(level, av1_fn_002be0f8(script, args));
    Object *object = (Object *)PS2_PTR(((const Script *)PS2_PTR(script))->object);
    Vector points[4];
    Vector back;

    points[0] = object->position;
    ps2_u128 ahead = mover_direction(&object->mover);
    points[1].v = add(points[0].v, times(ahead, 4.0f));
    points[3] = goal;
    back.v = subtract(object->position.v, points[3].v);
    if (!normalize(&back)) back.v = vector(0.0f, 0.0f, 1.0f);
    back.v = times(back.v, 4.0f);
    points[2].v = add(points[3].v, back.v);
    av1_fn_00322968(&object->mover, points, 4, 0);
}
