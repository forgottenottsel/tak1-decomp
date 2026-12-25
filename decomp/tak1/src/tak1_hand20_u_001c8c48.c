#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002d2be0(void);
extern s32 av1_fn_002d2d98(s32 table, const char *name);
extern s32 av1_fn_002d2fc8(s32 table, const char *name, s32 hash);
/* "TheRightWay" */
extern const char av1_g_00422060[];
/* radians in a degree */
extern f32 av1_gp_0042b860;

typedef struct {
    u8 pad00[0x18];
    s16 tangent_delta; /* 0x18 */
    s16 tangent_index;
    s32 tangent;       /* 0x1c: ps2_u128 (this, f32 distance) */
    s16 nearest_delta; /* 0x20 */
    s16 nearest_index;
    s32 nearest;       /* 0x24: f32 (this, ps2_u128 position) */
} PathVTable;

typedef struct {
    u8 pad00[0x14];
    s32 methods;       /* 0x14: PathVTable */
} Path;

static __inline__ const PathVTable *vtable(s32 path) { return (const PathVTable *)PS2_PTR(((const Path *)PS2_PTR(path))->methods); }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 p, one;
    f32 f;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, p, a, b);
    PS2_VU0J_ADDAY_H(acc, p);
    PS2_VU0J_MADDZ_H(p, one, acc, p);
    PS2_VU0J_QMFC2(f, p);
    return f;
}

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static __inline__ void set_y(ps2_u128 *v, f32 y) { PS2_VU0J_SETI_K(y, *v, y); }

#define NARROW_ANGLE 60.0f
#define WIDE_ANGLE 120.0f

static __inline__ f32 radians(f32 degrees) { return av1_gp_0042b860 * degrees; }

static __inline__ f32 cosine(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0xb0, angle);
    return r;
}

/* True unless a and b have opposite signs. */
static __inline__ u8 same_side(f32 a, f32 b) {
    if (a == 0.0f || b == 0.0f) return 1;
    if (a < 0.0f && b < 0.0f) return 1;
    if (a > 0.0f && b > 0.0f) return 1;
    return 0;
}

static __inline__ u8 opposite(f32 a, f32 b) { return !same_side(a, b); }

static __inline__ s32 square_root(f32 x) {
    s32 bits;
    PS2_FPU_SQRT_S(x, x);
    PS2_FPU_MFC1(bits, x);
    return bits;
}

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

static __inline__ s32 points_away(ps2_u128 v, ps2_u128 dir, f32 limit) { return dot(v, dir) < limit; }

/* -1 when heading points away from dir, else 1. Along the path called "TheRightWay" the limit is 60 degrees, or 120 when
 * dir already follows the path. */
f32 func_001C8C48(const ps2_u128 *heading, const ps2_u128 *dir, const ps2_u128 *position) {
    ps2_u128 v, start;
    f32 limit = 0.0f;
    f32 y, dir_y;
    u8 away;
    s32 table = av1_fn_002d2be0();
    s32 path;

    path = av1_fn_002d2fc8(table, av1_g_00422060, av1_fn_002d2d98(av1_fn_002d2be0(), av1_g_00422060));
    if (path != 0) {
        f32 distance = PS2_CALLFN(f32, (s32, ps2_u128), vtable(path)->nearest)(path + vtable(path)->nearest_delta, *position);
        ps2_u128 tangent = PS2_CALLFN(ps2_u128, (s32, f32), vtable(path)->tangent)(path + vtable(path)->tangent_delta, distance);
        limit = cosine(dot(*dir, tangent) >= 0.0f ? radians(WIDE_ANGLE) : radians(NARROW_ANGLE));
    }
    v = *heading;
    y = vec_y(v);
    dir_y = vec_y(*dir);
    start = v;
    if (opposite(y, dir_y)) set_y(&v, 0.0f);
    if (dot(v, v) == 0.0f) v = start;
    v = vec_scale(v, 1.0f / as_float(square_root(dot(v, v))));
    away = points_away(v, *dir, limit);
    return away ? -1.0f : 1.0f;
}
