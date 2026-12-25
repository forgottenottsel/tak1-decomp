#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042a1ec;
extern void av1_fn_00220980(s32);
extern void av1_fn_00220ae0(s32);

typedef struct { s16 delta; s16 index; s32 code; } Virtual;
typedef struct { u8 pad_00[0x10]; Virtual set_time; } CurveTable;

typedef struct {
    u8 pad_00[0x14];
    s32 vtable;         /* CurveTable */
    u8 pad_18[0x54];
    f32 time;           /* 0x6c */
    f32 t;              /* 0x70: place on the current piece, 0 to 1 */
    s32 point[4];       /* 0x74: the piece's control points */
} Curve;

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 f) {
    ps2_u128 s;
    ps2_u128 r;
    PS2_VU0J_QMTC2(s, f);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, s);
    return r;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}

static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}

/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

#define POINT(self, i) (*(const ps2_u128 *)PS2_PTR((self)->point[i]))

/* Direction of a cubic Bezier curve at a time: its derivative, made a unit vector. */
ps2_u128 func_002D5D70(Curve *self, f32 time) {
    ps2_u128 direction;
    f32 t;
    f32 u;
    f32 tt;
    f32 tu;
    f32 uu;

    if (self->time != time) {
        const CurveTable *table = (const CurveTable *)PS2_PTR(self->vtable);
        PS2_CALLFN(s32, (s32, f32), table->set_time.code)(PS2_ADDR(self) + table->set_time.delta, time);
    }
    av1_fn_00220980(av1_gp_0042a1ec);
    t = self->t;
    u = 1.0f - t;
    tt = t * t * 3.0f;
    tu = t * (u * 6.0f);
    uu = u * u * 3.0f;
    direction = vec_add(vec_add(vec_add(vec_scaled(POINT(self, 0), -uu), vec_scaled(POINT(self, 1), uu - tu)),
                                vec_scaled(POINT(self, 2), tu - tt)), vec_scaled(POINT(self, 3), tt));
    vec_normalize(&direction);
    av1_fn_00220ae0(av1_gp_0042a1ec);
    return direction;
}
